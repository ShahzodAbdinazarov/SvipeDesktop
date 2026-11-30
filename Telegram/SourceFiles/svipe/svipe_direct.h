/*
Svipe Desktop — Svipe additions to Telegram Desktop.

"Send via Svipe" (Android: SvipeDirect.java). 1:1 text messages that travel through the Svipe
backend (/v1/direct) only, never through Telegram. Phase 1: private chats, text, polling.

On this client a Svipe message is a client-side item (MessageFlag::Local), which tdesktop already
keeps out of every server call and places by date into the loaded range of the history. The server
holds the history, so it is fetched again from the start on every launch; only the unsent outbox is
kept on disk. The wire body is the app-neutral JSON both clients share:
  {"v":1,"text":..,"entities":[{"t":"bold","o":0,"l":4},..],"reply_to":<client_id>,"fwd":{..}}
*/
#pragma once

class DocumentData;
class History;
struct FilePrepareResult;
struct TextWithTags;
class HistoryItem;
class PeerData;
class QPainter;

namespace Main {
class Session;
} // namespace Main

namespace Ui {
struct PreparedFile;
} // namespace Ui

namespace Settings::Builder {
class SectionBuilder;
} // namespace Settings::Builder

namespace Svipe::Direct {

void Start(not_null<Main::Session*> session);
void OnChatOpened(not_null<History*> history);

// Private chats with a real person: no bots, not Saved Messages, no service accounts.
[[nodiscard]] bool CanSendTo(not_null<PeerData*> peer);
[[nodiscard]] bool IsDirect(not_null<const HistoryItem*> item);

// The reply target only travels when it is itself a Svipe message.
void Send(
	not_null<History*> history,
	TextWithEntities text,
	HistoryItem *replyTo);

// Forward a Svipe message to `to` via Svipe as well. A target Svipe cannot reach yet gets nothing
// and the user is told — the text never goes to Telegram.
void Forward(
	not_null<History*> to,
	not_null<HistoryItem*> item,
	bool dropAuthor);

// Files (phase 2): each file is its own message, the caption goes with the last one. The bytes go
// to Svipe's storage (POST /v1/direct/files + PUT), then an ordinary direct message carries
// {"file":{"id","name","size","mime","sha256"}}. On screen it is a document of its own, never with a
// Telegram location; received files download into the download folder and are checked by SHA-256.
struct LocalFile {
	QString path; // empty for pasted content
	QString name;
	QString mime;
	QByteArray content;
};
void SendFiles(
	not_null<History*> history,
	std::vector<LocalFile> files,
	TextWithEntities caption,
	HistoryItem *replyTo);

// A Svipe file's document (DocumentData::isNull / save hooks).
[[nodiscard]] bool IsFile(not_null<const DocumentData*> document);
// Opening / saving a Svipe file: downloads it from Svipe (to `toFile` when given) or copies the
// local one. True when the document is a Svipe file, which Telegram must never try to load.
bool HandleSave(not_null<DocumentData*> document, const QString &toFile);
// The ring's cancel on a downloading Svipe file. True when a download was stopped.
bool CancelDownload(not_null<HistoryItem*> item);

// "APK files only via Svipe" (default on; Telegram bans accounts for sending APKs). When on, an APK
// never goes to Telegram: to a person it goes via Svipe, anywhere else it is refused with a toast.
// The hooks sit at the choke points every send path passes through:
[[nodiscard]] bool ApkOnly(not_null<Main::Session*> session);
[[nodiscard]] bool IsApk(const QString &name, const QString &mime);
[[nodiscard]] bool IsApkItem(not_null<const HistoryItem*> item);
// ApiWrap::sendFiles: takes the APKs out of `files` (before albums are built).
void DivertApkFiles(
	not_null<History*> history,
	std::vector<Ui::PreparedFile> &files,
	FullMsgId replyTo,
	bool special); // scheduled / quick reply / business: Svipe cannot honour it
// Api::SendConfirmedFile: every prepared upload (sendFile, editMedia, anything else). True = taken.
bool InterceptUpload(
	not_null<Main::Session*> session,
	const std::shared_ptr<FilePrepareResult> &file);
// Api::SendExistingDocument: a document already on Telegram's servers. True = taken.
bool DivertApkDocument(
	not_null<History*> history,
	not_null<DocumentData*> document,
	const TextWithTags &caption,
	bool special);
// Forwarding a Telegram message with an APK (ApiWrap::forwardMessages, the share box). True =
// taken: sent via Svipe (from the local file, downloaded from Telegram first if needed) or refused.
bool DivertApkForward(
	not_null<History*> to,
	not_null<HistoryItem*> item,
	bool dropAuthor,
	bool dropCaption);
void BuildSettings(::Settings::Builder::SectionBuilder &builder);

// The user deleted it: my own is withdrawn for both sides on the server, the peer's only here.
void OnDelete(not_null<HistoryItem*> item);

// The mark before the time: the Svipe logo in the date colour.
[[nodiscard]] int MarkWidth();
void PaintMark(QPainter &p, int left, int top, const QColor &color);

[[nodiscard]] QString SendLabel();
[[nodiscard]] QString MenuHint();

} // namespace Svipe::Direct
