/*
Svipe Desktop — Svipe additions to Telegram Desktop.
*/
#include "svipe/svipe_direct.h"

#include "api/api_text_entities.h"
#include "base/random.h"
#include "base/timer_rpl.h"
#include "base/unixtime.h"
#include "core/application.h"
#include "core/core_settings.h"
#include "core/file_location.h"
#include "core/file_utilities.h"
#include "core/mime_type.h"
#include "data/data_document.h"
#include "data/data_media_types.h"
#include "api/api_chat_participants.h"
#include "apiwrap.h"
#include "data/data_channel.h"
#include "data/data_chat.h"
#include "data/data_peer.h"
#include "data/data_session.h"
#include "data/data_user.h"
#include "data/stickers/data_custom_emoji.h"
#include "history/history.h"
#include "history/history_item.h"
#include "history/history_item_components.h"
#include "main/main_session.h"
#include "settings/settings_builder.h"
#include "storage/localimageloader.h"
#include "ui/chat/attach/attach_prepare.h"
#include "ui/widgets/buttons.h"
#include "styles/style_settings.h"
#include "platform/platform_file_utilities.h"
#include "storage/storage_account.h"
#include "svipe/svipe_api.h"
#include "svipe/svipe_auth.h"
#include "svipe/svipe_storage.h"
#include "svipe/svipe_strings.h"
#include "ui/text/text_entity.h"
#include "ui/toast/toast.h"
#include "styles/style_chat.h"

#include <QtCore/QCryptographicHash>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QRegularExpression>
#include <QtNetwork/QNetworkReply>
#include <QtSvg/QSvgRenderer>

namespace Svipe::Direct {
namespace {

const auto kOutboxKey = u"svipe_direct_outbox"_q;
const auto kFilesKey = u"svipe_direct_files"_q; // file id -> where its bytes are on this computer
const auto kApkOnlyKey = u"svipe_apk_only"_q;
constexpr auto kRecipientsTtl = 30 * 60 * crl::time(1000);
constexpr auto kChannelPage = 200;
constexpr auto kMaxRecipients = 20000; // the server's limit
constexpr auto kMaxFileSize = int64(2) * 1024 * 1024 * 1024; // the server's limit
constexpr auto kPollInterval = 10 * crl::time(1000);
constexpr auto kPageLimit = 200;

// The Svipe logo, cropped to the mark (svipe_direct_mark.xml on Android).
const auto kMarkSvg = QByteArray(R"SVG(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 66 66"><g transform="translate(-19.558 -19.599) scale(0.0023659)" fill="#fff" fill-rule="evenodd"><path d="M25498.76 29195.39c-155.24,51.32 -352.81,210.12 -500.07,305.27 -161.01,104.04 -330.92,210.65 -493.19,316.29 -323.82,210.79 -642.7,405.42 -960.32,618.99 -30.72,45.53 -8.19,34.27 -76.6,77.91 -91.28,58.23 124.3,-25.18 -90.23,31.6 -315.66,219.5 -2495.26,1635.6 -2703.64,1715.73 -80.8,140.01 -550.32,314.14 -775.15,387.98 -1700.73,558.53 -3198.1,-1044.91 -2784.81,-2856.86 95.9,-420.48 521.37,-1432.86 776.94,-1563.35 138.63,-412.96 1251.1,-1178.56 1795.36,-1432.27 304.23,-141.83 607.41,-350.91 662.4,-375.1 110.65,-152.41 326.14,-241.3 567.41,-739.01 182.41,-615.23 210.12,-691.5 34.15,-1322.6l-73.2 -100.18c-4.18,-7.88 -7.51,-16.91 -11.17,-24.86 -38.25,-83.18 -12.64,-87.16 -85.44,-186.66 -184.31,-251.93 -138.86,-96.96 -247.44,-414.87 -263.68,-251.93 -1502.65,-543.87 -2399.1,-1519.51 -251.73,-273.96 -580.91,-753.54 -768.11,-1202.96 -285.93,-686.46 -249.76,-905.71 -173.45,-1654.82 219.88,-431.56 260.79,-713.69 764.06,-1095.61 349.39,-265.15 865.2,-452.56 1414.83,-425.48 872.34,42.98 1721.93,683.06 2545.12,1161.05 914.5,531 6028.31,3655.28 6821.84,4277.45 614.9,482.1 1167.07,1535.95 795.43,2652.32 -329.28,989.13 -1058.29,1357.36 -1813.89,1885.56l-2221.73 1483.99zm-8308.5 -14239.2c-2071.96,7.53 -3978.48,-237.5 -5628.22,754.79 -620.68,373.33 -1275.94,898.62 -1693.34,1478.35 -1307.26,1815.61 -1230.68,2918.34 -1235.85,5097.82l-1.61 6342.34c-0.3,1068.42 -36.49,1890.44 266.35,2899 351.78,1171.56 1013.35,2182.91 1871.4,2919.76 1996.22,1714.24 3926.85,1406.39 6522.96,1404.64l9513.52 -1.29c643.54,0.98 2653.06,30.61 3142.13,-5.99 1472.8,-61.31 2961.53,-759.21 3889.63,-1769.75 827.44,-900.92 1558.8,-2166.59 1708.81,-3886.15 74.67,-856.02 17.93,-1914.91 19.87,-2793.47l0.9 -5602.39c0.22,-907.96 22.21,-1709.75 -212.99,-2558.24 -418.36,-1509.26 -1362.84,-2640.14 -2342.5,-3295.53 -1539.95,-1030.22 -2542.98,-978.88 -4620.26,-985.31 -3730.51,-11.55 -7470.46,-14.74 -11200.79,1.41z"/><path d="M8376.65 16888.12c99.45,-94.08 257.12,-431.91 364.47,-580.44 440.97,-610.09 766.96,-1011.05 1406.27,-1482.11 2052.58,-1512.42 3959.37,-1211.23 6475.09,-1203.69 877.87,2.63 3144.8,39.05 3869.27,-6.93l-3058.86 -5275.47c-909.55,-55.83 -3413.16,-48.64 -4247.06,152.74 -2135.4,515.67 -3822.25,2187.69 -4503.78,4304.37 -347.28,1078.56 -415.55,2994.25 -305.39,4091.53z"/><path d="M29056.31 13621.31c2316.89,39.76 3219.83,-64.34 5048.88,1225.17 1132.51,798.45 1619.77,1927.43 1751.49,2056.65 -33.89,-2455.16 197.45,-3997.47 -1339.86,-6097.73 -916.4,-1251.97 -2385.13,-2158.87 -3938.3,-2399.48 -698.48,-108.2 -1492.05,-75.87 -2222.71,-73.73 -773.44,2.26 -1575.77,19.66 -2345.91,0.1 56.85,189.17 1313.26,2292.78 1523.81,2654.68 379.52,652.32 1229.82,2058.04 1522.6,2634.35z"/><path d="M21974.63 13620.31l5606.57 1.45 -3041.43 -5276.25c-1076.67,-56 -3256.41,-15.06 -4429.01,-12.17l-1191.74 1.93c46.43,176.25 2007.28,3455.11 2280.03,3947.53 251,453.16 549.36,889.17 775.58,1337.5z"/></g></svg>)SVG");

// A file message's "file" object. `id` names the object on Svipe's storage; `sha256` is checked
// after every download.
struct FileInfo {
	QString id;
	QString name;
	int64 size = 0;
	QString mime;
	QString sha256;
};

struct Outgoing {
	PeerId peer = 0;
	QString clientId;
	QByteArray body; // without "file": that is added when the upload is done (WireBody)
	TimeId date = 0;
	std::optional<FileInfo> file;
	QString path; // the bytes to upload
	bool uploaded = false;
};

struct State {
	qint64 cursor = 0;
	bool syncing = false;
	bool again = false;
	std::vector<Outgoing> outbox;
	base::flat_map<QString, FullMsgId> byClientId;
	base::flat_map<FullMsgId, QString> clientIdOf;
	base::flat_set<QString> gone; // withdrawn, or deleted here
	bool outboxShown = false;

	// Files. A Svipe file is a DocumentData of its own (DocIdFor), never with a Telegram location.
	base::flat_map<QString, FileInfo> files; // by file id
	base::flat_map<DocumentId, QString> fileOfDocument;
	base::flat_map<QString, QString> localPaths; // persisted in kFilesKey
	base::flat_map<QString, QPointer<QNetworkReply>> downloads; // by file id
	QString uploading; // client id of the outbox entry being uploaded
	QPointer<QNetworkReply> uploadReply;
	base::flat_set<QString> quotaWarned;
	base::flat_map<int, rpl::lifetime> apkWaits; // Telegram downloads before a Svipe upload
	int apkWaitKey = 0;

	// Groups and channels: the server cannot see Telegram membership, the sender's member list is the
	// audience. Cached per chat.
	struct Recipients {
		std::vector<uint64> users;
		crl::time fetched = 0;
		std::vector<Fn<void(std::vector<uint64>)>> waiting;
	};
	base::flat_map<PeerId, Recipients> recipients;
	rpl::lifetime lifetime;
};

base::flat_map<not_null<Main::Session*>, std::unique_ptr<State>> States;

[[nodiscard]] State &StateFor(not_null<Main::Session*> session) {
	const auto i = States.find(session);
	if (i != end(States)) {
		return *i->second;
	}
	session->lifetime().add([=] {
		States.remove(session);
	});
	return *States.emplace(
		session,
		std::make_unique<State>()).first->second;
}

[[nodiscard]] QString NewClientId() {
	auto bytes = QByteArray(16, Qt::Uninitialized);
	base::RandomFill(bytes.data(), bytes.size());
	return QString::fromLatin1(bytes.toHex());
}

[[nodiscard]] bool IsClientId(const QString &value) {
	static const auto re = QRegularExpression(u"^[0-9a-f]{32}$"_q);
	return re.match(value).hasMatch();
}

// Bot-API style chat ids, as the server keeps them: basic group -id, supergroup/channel -(1e12 + id).
constexpr auto kChannelShift = int64(1000000000000);

[[nodiscard]] int64 ChatIdOf(PeerId peer) {
	if (peerIsChat(peer)) {
		return -int64(peerToChat(peer).bare);
	} else if (peerIsChannel(peer)) {
		return -(kChannelShift + int64(peerToChannel(peer).bare));
	}
	return 0;
}

[[nodiscard]] PeerId PeerFromChatId(int64 chatId) {
	if (chatId <= -kChannelShift - 1) {
		return peerFromChannel(ChannelId(uint64(-chatId - kChannelShift)));
	} else if (chatId < 0) {
		return peerFromChat(ChatId(uint64(-chatId)));
	}
	return PeerId();
}

// "peer_tg_id" for a person, "chat_id" for a group or channel.
void AddAddress(QJsonObject &o, PeerId peer) {
	if (const auto chatId = ChatIdOf(peer)) {
		o.insert(u"chat_id"_q, double(chatId));
	} else {
		o.insert(u"peer_tg_id"_q, double(peerToUser(peer).bare));
	}
}

// ---- wire format (shared with Android SvipeDirect.encodeBody / decodeBody) ----

[[nodiscard]] QJsonArray EntitiesToJson(const EntitiesInText &entities) {
	auto result = QJsonArray();
	for (const auto &e : entities) {
		auto j = QJsonObject();
		auto t = QString();
		switch (e.type()) {
		case EntityType::Bold: t = u"bold"_q; break;
		case EntityType::Italic: t = u"italic"_q; break;
		case EntityType::Underline: t = u"underline"_q; break;
		case EntityType::StrikeOut: t = u"strike"_q; break;
		case EntityType::Spoiler: t = u"spoiler"_q; break;
		case EntityType::Code: t = u"code"_q; break;
		case EntityType::Pre:
			t = u"pre"_q;
			if (!e.data().isEmpty()) {
				j.insert(u"lang"_q, e.data());
			}
			break;
		case EntityType::CustomUrl:
			t = u"text_url"_q;
			j.insert(u"url"_q, e.data());
			break;
		case EntityType::Blockquote:
			t = u"blockquote"_q;
			if (!e.data().isEmpty()) {
				j.insert(u"collapsed"_q, true);
			}
			break;
		case EntityType::CustomEmoji: {
			const auto id = Data::ParseCustomEmojiData(e.data());
			if (!id) {
				continue;
			}
			t = u"custom_emoji"_q;
			j.insert(u"doc"_q, QString::number(id)); // string: a double loses 64-bit ids
		} break;
		case EntityType::MentionName: {
			const auto fields = TextUtilities::MentionNameDataToFields(
				e.data());
			if (!fields.userId) {
				continue;
			}
			t = u"mention_name"_q;
			j.insert(u"user"_q, double(fields.userId));
		} break;
		case EntityType::Url: t = u"url"_q; break;
		case EntityType::Email: t = u"email"_q; break;
		case EntityType::Mention: t = u"mention"_q; break;
		case EntityType::Hashtag: t = u"hashtag"_q; break;
		case EntityType::Cashtag: t = u"cashtag"_q; break;
		case EntityType::BotCommand: t = u"bot_command"_q; break;
		case EntityType::Phone: t = u"phone"_q; break;
		default: continue;
		}
		j.insert(u"t"_q, t);
		j.insert(u"o"_q, e.offset());
		j.insert(u"l"_q, e.length());
		result.push_back(j);
	}
	return result;
}

[[nodiscard]] EntitiesInText EntitiesFromJson(
		not_null<Main::Session*> session,
		const QJsonArray &list,
		int textLength) {
	auto result = EntitiesInText();
	for (const auto &value : list) {
		const auto j = value.toObject();
		const auto t = j.value(u"t"_q).toString();
		const auto o = j.value(u"o"_q).toInt(-1);
		const auto l = j.value(u"l"_q).toInt(0);
		if (o < 0 || l <= 0 || o + l > textLength) {
			continue;
		}
		auto type = EntityType::Invalid;
		auto data = QString();
		if (t == u"bold"_q) type = EntityType::Bold;
		else if (t == u"italic"_q) type = EntityType::Italic;
		else if (t == u"underline"_q) type = EntityType::Underline;
		else if (t == u"strike"_q) type = EntityType::StrikeOut;
		else if (t == u"spoiler"_q) type = EntityType::Spoiler;
		else if (t == u"code"_q) type = EntityType::Code;
		else if (t == u"pre"_q) {
			type = EntityType::Pre;
			data = j.value(u"lang"_q).toString();
		} else if (t == u"text_url"_q) {
			type = EntityType::CustomUrl;
			data = j.value(u"url"_q).toString();
		} else if (t == u"blockquote"_q) {
			type = EntityType::Blockquote;
			data = j.value(u"collapsed"_q).toBool() ? u"1"_q : QString();
		} else if (t == u"custom_emoji"_q) {
			const auto id = j.value(u"doc"_q).toString().toULongLong();
			if (!id) {
				continue;
			}
			type = EntityType::CustomEmoji;
			data = Data::SerializeCustomEmojiId(id);
		} else if (t == u"mention_name"_q) {
			const auto user = uint64(j.value(u"user"_q).toDouble());
			if (!user) {
				continue;
			}
			type = EntityType::MentionName;
			data = TextUtilities::MentionNameDataFromFields({
				.selfId = session->userId().bare,
				.userId = user,
			});
		} else if (t == u"url"_q) type = EntityType::Url;
		else if (t == u"email"_q) type = EntityType::Email;
		else if (t == u"mention"_q) type = EntityType::Mention;
		else if (t == u"hashtag"_q) type = EntityType::Hashtag;
		else if (t == u"cashtag"_q) type = EntityType::Cashtag;
		else if (t == u"bot_command"_q) type = EntityType::BotCommand;
		else if (t == u"phone"_q) type = EntityType::Phone;
		else continue;
		result.push_back(EntityInText(type, o, l, data));
	}
	return result;
}

[[nodiscard]] QJsonObject FileToJson(const FileInfo &file) {
	auto result = QJsonObject{
		{ u"id"_q, file.id },
		{ u"name"_q, file.name },
		{ u"size"_q, double(file.size) },
		{ u"mime"_q, file.mime },
	};
	if (!file.sha256.isEmpty()) {
		result.insert(u"sha256"_q, file.sha256);
	}
	return result;
}

// Only a bare file name survives: the sender's name must never become a path here.
[[nodiscard]] QString SafeFileName(QString name) {
	name = QFileInfo(name.replace('\\', '/')).fileName().trimmed();
	static const auto bad = QRegularExpression(u"[\\x00-\\x1f:*?\"<>|]"_q);
	name.replace(bad, u"_"_q);
	while (name.startsWith('.')) {
		name = name.mid(1);
	}
	if (name.isEmpty()) {
		name = u"file"_q;
	}
	return name.left(200);
}

[[nodiscard]] std::optional<FileInfo> FileFromJson(const QJsonObject &o) {
	auto result = FileInfo{
		.id = o.value(u"id"_q).toString(),
		.name = SafeFileName(o.value(u"name"_q).toString()),
		.size = int64(o.value(u"size"_q).toDouble()),
		.mime = o.value(u"mime"_q).toString().trimmed().toLower(),
		.sha256 = o.value(u"sha256"_q).toString().toLower(),
	};
	static const auto sha = QRegularExpression(u"^[0-9a-f]{64}$"_q);
	if (!IsClientId(result.id)
		|| result.size <= 0
		|| result.size > kMaxFileSize) {
		return std::nullopt;
	}
	if (!sha.match(result.sha256).hasMatch()) {
		result.sha256 = QString();
	}
	if (result.mime.isEmpty() || result.mime.size() > 128) {
		result.mime = u"application/octet-stream"_q;
	}
	return result;
}

struct Fwd {
	PeerId from = 0;
	QString name;
	TimeId date = 0;
};

struct Body {
	TextWithEntities text;
	QString replyClientId;
	std::optional<Fwd> fwd;
	std::optional<FileInfo> file;
};

[[nodiscard]] QByteArray EncodeBody(
		const TextWithEntities &text,
		const QString &replyClientId,
		const std::optional<Fwd> &fwd) {
	auto o = QJsonObject();
	o.insert(u"v"_q, 1);
	o.insert(u"text"_q, text.text);
	const auto entities = EntitiesToJson(text.entities);
	if (!entities.isEmpty()) {
		o.insert(u"entities"_q, entities);
	}
	if (!replyClientId.isEmpty()) {
		o.insert(u"reply_to"_q, replyClientId);
	}
	if (fwd) {
		auto f = QJsonObject();
		if (peerIsUser(fwd->from)) {
			f.insert(u"user"_q, double(peerToUser(fwd->from).bare));
		} else if (peerIsChannel(fwd->from)) {
			f.insert(u"channel"_q, double(peerToChannel(fwd->from).bare));
		}
		if (!fwd->name.isEmpty()) {
			f.insert(u"name"_q, fwd->name);
		}
		f.insert(u"date"_q, fwd->date);
		o.insert(u"fwd"_q, f);
	}
	return QJsonDocument(o).toJson(QJsonDocument::Compact);
}

[[nodiscard]] std::optional<Body> DecodeBody(
		not_null<Main::Session*> session,
		const QByteArray &bytes) {
	const auto document = QJsonDocument::fromJson(bytes);
	if (!document.isObject()) {
		return std::nullopt;
	}
	const auto o = document.object();
	auto result = Body();
	result.text.text = o.value(u"text"_q).toString();
	if (o.contains(u"file"_q)) {
		result.file = FileFromJson(o.value(u"file"_q).toObject());
		if (!result.file) {
			return std::nullopt;
		}
	}
	if (result.text.text.isEmpty() && !result.file) {
		return std::nullopt;
	}
	result.text.entities = EntitiesFromJson(
		session,
		o.value(u"entities"_q).toArray(),
		result.text.text.size());
	const auto reply = o.value(u"reply_to"_q).toString();
	if (IsClientId(reply)) {
		result.replyClientId = reply;
	}
	if (o.contains(u"fwd"_q)) {
		const auto f = o.value(u"fwd"_q).toObject();
		auto fwd = Fwd();
		if (f.contains(u"user"_q)) {
			fwd.from = peerFromUser(UserId(uint64(f.value(u"user"_q).toDouble())));
		} else if (f.contains(u"channel"_q)) {
			fwd.from = peerFromChannel(
				ChannelId(uint64(f.value(u"channel"_q).toDouble())));
		}
		fwd.name = f.value(u"name"_q).toString();
		fwd.date = f.value(u"date"_q).toInt();
		if (fwd.from || !fwd.name.isEmpty()) {
			result.fwd = fwd;
		}
	}
	return result;
}

[[nodiscard]] QByteArray WireBody(const Outgoing &entry) {
	if (!entry.file) {
		return entry.body;
	}
	auto o = QJsonDocument::fromJson(entry.body).object();
	o.insert(u"file"_q, FileToJson(*entry.file));
	return QJsonDocument(o).toJson(QJsonDocument::Compact);
}

// ---- files on this computer ----

// A Svipe file's document id: from its file id, so every launch (and both sides) agree.
[[nodiscard]] DocumentId DocIdFor(const QString &fileId) {
	return DocumentId(fileId.left(16).toULongLong(nullptr, 16) | 1ULL);
}

[[nodiscard]] not_null<DocumentData*> DocumentFor(
		not_null<Main::Session*> session,
		const QString &fileId) {
	return session->data().document(DocIdFor(fileId));
}

void LoadPaths(not_null<Main::Session*> session) {
	const auto o = Storage::Get(session, kFilesKey).toObject();
	auto &paths = StateFor(session).localPaths;
	for (auto i = o.begin(); i != o.end(); ++i) {
		if (IsClientId(i.key()) && !i.value().toString().isEmpty()) {
			paths[i.key()] = i.value().toString();
		}
	}
}

void RememberPath(
		not_null<Main::Session*> session,
		const QString &fileId,
		const QString &path) {
	auto &state = StateFor(session);
	state.localPaths[fileId] = path;
	auto o = QJsonObject();
	for (const auto &[id, value] : state.localPaths) {
		o.insert(id, value);
	}
	Storage::Set(session, kFilesKey, o);
}

// The file is on disk with the right size: the item opens it like a downloaded Telegram document.
bool AttachLocal(not_null<Main::Session*> session, const QString &fileId) {
	auto &state = StateFor(session);
	const auto info = state.files.find(fileId);
	const auto path = state.localPaths.find(fileId);
	if (info == end(state.files) || path == end(state.localPaths)) {
		return false;
	}
	const auto file = QFileInfo(path->second);
	if (!file.isFile() || file.size() != info->second.size) {
		return false;
	}
	const auto document = DocumentFor(session, fileId);
	document->setLocation(Core::FileLocation(file.absoluteFilePath()));
	session->data().documentLoadDone(document);
	return true;
}

// The ring on the item: upload or download progress (DocumentData::uploadingData draws it).
void SetProgress(
		not_null<Main::Session*> session,
		const QString &fileId,
		int64 done,
		int64 total) {
	const auto document = DocumentFor(session, fileId);
	if (!document->uploadingData) {
		document->uploadingData = std::make_unique<Data::UploadState>(total);
	}
	document->uploadingData->size = total;
	document->uploadingData->offset = std::clamp(done, int64(0), total);
	session->data().documentLoadProgress(document);
}

void ClearProgress(not_null<Main::Session*> session, const QString &fileId) {
	const auto document = DocumentFor(session, fileId);
	if (document->uploadingData) {
		document->uploadingData = nullptr;
		session->data().documentLoadDone(document);
	}
}

[[nodiscard]] QString DownloadDirectory(not_null<Main::Session*> session) {
	auto path = Core::App().settings().downloadPath();
	if (path.isEmpty()) {
		path = File::DefaultDownloadPath(session);
	} else if (path == u"tmp"_q) {
		path = session->local().tempDirectory();
	}
	QDir().mkpath(path);
	return path.endsWith('/') ? path : (path + '/');
}

[[nodiscard]] QString UniquePath(const QString &directory, const QString &name) {
	const auto info = QFileInfo(name);
	const auto base = info.completeBaseName();
	const auto suffix = info.suffix().isEmpty()
		? QString()
		: ('.' + info.suffix());
	auto result = directory + name;
	for (auto i = 1; QFileInfo::exists(result); ++i) {
		result = directory + base + u" (%1)"_q.arg(i) + suffix;
	}
	return result;
}

// SHA-256 of a file read in chunks, off the main thread. Empty when it is gone or changed size.
[[nodiscard]] QString HashFile(const QString &path, int64 size) {
	auto file = QFile(path);
	if (!file.open(QIODevice::ReadOnly) || file.size() != size) {
		return QString();
	}
	auto hash = QCryptographicHash(QCryptographicHash::Sha256);
	return hash.addData(&file)
		? QString::fromLatin1(hash.result().toHex())
		: QString();
}

void Download(
	not_null<Main::Session*> session,
	const QString &fileId,
	const QString &toFile);

[[nodiscard]] MTPMessageMedia FileMedia(const FileInfo &file, TimeId date) {
	return MTP_messageMediaDocument(
		MTP_flags(MTPDmessageMediaDocument::Flag::f_document),
		MTP_document(
			MTP_flags(MTPDdocument::Flag(0)),
			MTP_long(DocIdFor(file.id)),
			MTP_long(0), // no access hash: Telegram has never seen it
			MTP_bytes(QByteArray()),
			MTP_int(date),
			MTP_string(file.mime),
			MTP_long(file.size),
			MTPVector<MTPPhotoSize>(),
			MTPVector<MTPVideoSize>(),
			MTP_int(0), // no dc
			MTP_vector<MTPDocumentAttribute>(
				1,
				MTP_documentAttributeFilename(MTP_string(file.name)))),
		MTPVector<MTPDocument>(), // alt_documents
		MTPPhoto(), // video_cover
		MTPint(), // video_timestamp
		MTPint()); // ttl_seconds
}

// ---- items ----

// My own message: from me, or in a channel a post of the channel.
[[nodiscard]] PeerId AuthorFor(not_null<History*> history) {
	return history->peer->isBroadcast()
		? history->peer->id
		: history->session().userPeerId();
}

[[nodiscard]] MTPMessage BuildMessage(
		not_null<History*> history,
		MsgId id,
		PeerId from,
		bool out,
		TimeId date,
		const TextWithEntities &text,
		MsgId replyTo,
		const std::optional<Fwd> &fwd,
		const std::optional<FileInfo> &file) {
	using Flag = MTPDmessage::Flag;
	const auto session = &history->session();
	const auto entities = ::Api::EntitiesToMTP(
		session,
		text.entities,
		::Api::ConvertOption::SkipLocal);
	const auto flags = Flag::f_from_id
		| (out ? Flag::f_out : Flag())
		| (entities.v.isEmpty() ? Flag() : Flag::f_entities)
		| (fwd ? Flag::f_fwd_from : Flag())
		| (file ? Flag::f_media : Flag())
		| (history->peer->isSelf() ? Flag::f_saved_peer_id : Flag())
		| ((from == history->peer->id && history->peer->isBroadcast())
			? Flag::f_post
			: Flag())
		| (replyTo ? Flag::f_reply_to : Flag());
	const auto fwdHeader = [&]() -> MTPMessageFwdHeader {
		if (!fwd) {
			return MTPMessageFwdHeader();
		}
		using FwdFlag = MTPDmessageFwdHeader::Flag;
		return MTP_messageFwdHeader(
			MTP_flags((fwd->from ? FwdFlag::f_from_id : FwdFlag())
				| (fwd->name.isEmpty() ? FwdFlag() : FwdFlag::f_from_name)),
			fwd->from ? peerToMTP(fwd->from) : MTPPeer(),
			MTP_string(fwd->name),
			MTP_int(fwd->date),
			MTPint(), // channel_post
			MTPstring(), // post_author
			MTPPeer(), // saved_from_peer
			MTPint(), // saved_from_msg_id
			MTPPeer(), // saved_from_id
			MTPstring(), // saved_from_name
			MTPint(), // saved_date
			MTPstring()); // psa_type
	}();
	const auto replyHeader = replyTo
		? MTP_messageReplyHeader(
			MTP_flags(MTPDmessageReplyHeader::Flag::f_reply_to_msg_id),
			MTP_int(replyTo.bare),
			MTPPeer(),
			MTPMessageFwdHeader(),
			MTPMessageMedia(),
			MTPint(), // reply_to_top_id
			MTPstring(), // quote_text
			MTPVector<MTPMessageEntity>(),
			MTPint(), // quote_offset
			MTPint(), // todo_item_id
			MTPbytes(), // poll_option
			MTPVector<MTPRichText>()) // quote_rich
		: MTPMessageReplyHeader();
	return MTP_message(
		MTP_flags(flags),
		MTP_int(id.bare),
		peerToMTP(from),
		MTPint(), // from_boosts_applied
		MTPstring(), // from_rank
		peerToMTP(history->peer->id),
		(history->peer->isSelf()
			? peerToMTP(history->peer->id)
			: MTPPeer()), // saved_peer_id: my own notes in Saved Messages
		fwdHeader,
		MTPlong(), // via_bot_id
		MTPlong(), // via_business_bot_id
		MTPPeer(), // guestchat_via_from
		replyHeader,
		MTP_int(date),
		MTP_string(text.text),
		file ? FileMedia(*file, date) : MTPMessageMedia(),
		MTPReplyMarkup(),
		entities,
		MTPint(), // views
		MTPint(), // forwards
		MTPMessageReplies(),
		MTPint(), // edit_date
		MTPstring(), // post_author
		MTPlong(), // grouped_id
		MTPMessageReactions(),
		MTPVector<MTPRestrictionReason>(),
		MTPint(), // ttl_period
		MTPint(), // quick_reply_shortcut_id
		MTPlong(), // effect
		MTPFactCheck(),
		MTPint(), // report_delivery_until_date
		MTPlong(), // paid_message_stars
		MTPSuggestedPost(),
		MTPint(), // schedule_repeat_period
		MTPstring(), // summary_from_language
		MTPRichMessage());
}

HistoryItem *Show(
		not_null<History*> history,
		const QString &clientId,
		PeerId from,
		bool out,
		TimeId date,
		const TextWithEntities &text,
		const QString &replyClientId,
		const std::optional<Fwd> &fwd,
		const std::optional<FileInfo> &file = std::nullopt,
		const QString &localPath = QString()) {
	const auto session = &history->session();
	auto &state = StateFor(session);
	if (state.byClientId.contains(clientId) || state.gone.contains(clientId)) {
		return nullptr;
	}
	if (file) {
		// Before the item exists, so its document is a Svipe file from the first paint on.
		state.files[file->id] = *file;
		state.fileOfDocument[DocIdFor(file->id)] = file->id;
		if (!localPath.isEmpty()
			&& state.localPaths[file->id] != localPath) {
			RememberPath(session, file->id, localPath);
		}
	}
	auto replyTo = MsgId();
	if (!replyClientId.isEmpty()) {
		const auto i = state.byClientId.find(replyClientId);
		if (i != end(state.byClientId)) {
			replyTo = i->second.msg;
		}
	}
	const auto id = session->data().nextLocalMessageId();
	const auto item = history->createItem(
		id,
		BuildMessage(history, id, from, out, date, text, replyTo, fwd, file),
		// Never on Telegram's servers: keeps it out of read requests and every other server call.
		MessageFlag::Local);
	state.byClientId.emplace(clientId, item->fullId());
	state.clientIdOf.emplace(item->fullId(), clientId);
	history->checkLocalMessages();
	if (file
		&& !AttachLocal(session, file->id)
		&& !out
		&& !state.localPaths.contains(file->id)) {
		// Received and never downloaded here: fetch it now. Once downloaded and then removed by
		// the user, it waits for a click instead of coming back on every launch.
		Download(session, file->id, QString());
	}
	return item;
}

// ---- outbox ----

void SaveOutbox(not_null<Main::Session*> session) {
	auto list = QJsonArray();
	for (const auto &entry : StateFor(session).outbox) {
		auto o = QJsonObject{
			{ u"client_id"_q, entry.clientId },
			{ u"body"_q, QString::fromLatin1(entry.body.toBase64()) },
			{ u"date"_q, double(entry.date) },
		};
		if (const auto chatId = ChatIdOf(entry.peer)) {
			o.insert(u"chat_id"_q, double(chatId));
		} else {
			o.insert(u"peer"_q, double(peerToUser(entry.peer).bare));
		}
		if (entry.file) {
			o.insert(u"file"_q, FileToJson(*entry.file));
			o.insert(u"path"_q, entry.path);
			o.insert(u"uploaded"_q, entry.uploaded);
		}
		list.push_back(o);
	}
	if (list.isEmpty()) {
		Storage::Remove(session, kOutboxKey);
	} else {
		Storage::Set(session, kOutboxKey, list);
	}
}

void LoadOutbox(not_null<Main::Session*> session) {
	auto &state = StateFor(session);
	for (const auto &value : Storage::Get(session, kOutboxKey).toArray()) {
		const auto o = value.toObject();
		auto entry = Outgoing{
			.peer = o.contains(u"chat_id"_q)
				? PeerFromChatId(int64(o.value(u"chat_id"_q).toDouble()))
				: peerFromUser(UserId(uint64(o.value(u"peer"_q).toDouble()))),
			.clientId = o.value(u"client_id"_q).toString(),
			.body = QByteArray::fromBase64(o.value(u"body"_q).toString().toLatin1()),
			.date = TimeId(o.value(u"date"_q).toDouble()),
		};
		if (o.contains(u"file"_q)) {
			entry.file = FileFromJson(o.value(u"file"_q).toObject());
			entry.path = o.value(u"path"_q).toString();
			entry.uploaded = o.value(u"uploaded"_q).toBool();
			if (!entry.file || entry.path.isEmpty()) {
				continue;
			}
		}
		if (entry.peer && IsClientId(entry.clientId) && !entry.body.isEmpty()) {
			state.outbox.push_back(std::move(entry));
		}
	}
}

void Sync(not_null<Main::Session*> session);

// Unsent messages are on screen after a restart too (uploading files resume from the start).
void ShowOutbox(not_null<Main::Session*> session) {
	auto &state = StateFor(session);
	const auto entries = state.outbox;
	for (const auto &entry : entries) {
		const auto body = DecodeBody(session, WireBody(entry));
		if (!body) {
			continue;
		}
		const auto item = Show(
			session->data().history(entry.peer),
			entry.clientId,
			AuthorFor(session->data().history(entry.peer)),
			true,
			entry.date ? entry.date : base::unixtime::now(),
			body->text,
			body->replyClientId,
			body->fwd,
			entry.file,
			entry.path);
		if (item && entry.file && !entry.uploaded) {
			SetProgress(session, entry.file->id, 0, entry.file->size);
		}
	}
}

void FinishSync(not_null<Main::Session*> session) {
	auto &state = StateFor(session);
	if (!std::exchange(state.outboxShown, true)) {
		ShowOutbox(session);
	}
	state.syncing = false;
	if (std::exchange(state.again, false)) {
		Sync(session);
	}
}

void ApplyUpdates(not_null<Main::Session*> session, const QJsonArray &items) {
	auto &state = StateFor(session);
	const auto self = session->userId().bare;
	for (const auto &value : items) {
		const auto it = value.toObject();
		const auto clientId = it.value(u"client_id"_q).toString();
		const auto from = uint64(it.value(u"from"_q).toDouble());
		const auto to = uint64(it.value(u"to"_q).toDouble());
		if (!IsClientId(clientId) || (from != self && to != self)) {
			continue;
		}
		const auto out = (from == self);
		const auto chatId = int64(it.value(u"chat_id"_q).toDouble());
		const auto peer = chatId
			? PeerFromChatId(chatId)
			: peerFromUser(UserId(out ? to : from));
		if (!peer) {
			continue;
		}
		if (it.value(u"deleted"_q).toBool()) {
			state.gone.emplace(clientId);
			const auto i = state.byClientId.find(clientId);
			if (i != end(state.byClientId)) {
				const auto id = i->second;
				state.byClientId.erase(i);
				state.clientIdOf.remove(id);
				if (const auto item = session->data().message(id)) {
					item->destroy();
				}
			}
			continue;
		}
		if (state.byClientId.contains(clientId)
			|| state.gone.contains(clientId)) {
			continue; // my own, already on screen
		}
		const auto body = DecodeBody(
			session,
			QByteArray::fromBase64(
				it.value(u"body_b64"_q).toString().toLatin1()));
		if (!body) {
			continue;
		}
		// In a channel it is a post of the channel, as Telegram shows them.
		const auto loaded = session->data().peerLoaded(peer);
		const auto author = (loaded && loaded->isBroadcast())
			? peer
			: peerFromUser(UserId(from));
		Show(
			session->data().history(peer),
			clientId,
			author,
			out,
			TimeId(it.value(u"date"_q).toInt()),
			body->text,
			body->replyClientId,
			body->fwd,
			body->file);
	}
}

void FinishRecipients(
		not_null<Main::Session*> session,
		PeerId peer,
		std::optional<std::vector<uint64>> users) {
	auto &entry = StateFor(session).recipients[peer];
	if (users) {
		entry.users = std::move(*users);
		entry.fetched = crl::now();
	}
	const auto self = session->userId().bare;
	entry.users.erase(ranges::remove(entry.users, self), end(entry.users));
	if (int(entry.users.size()) > kMaxRecipients) {
		entry.users.resize(kMaxRecipients);
	}
	const auto list = entry.users;
	for (const auto &callback : base::take(entry.waiting)) {
		callback(list);
	}
}

void RequestChannelMembers(
		not_null<Main::Session*> session,
		not_null<ChannelData*> channel,
		std::shared_ptr<std::vector<uint64>> users) {
	const auto peer = channel->id;
	session->api().request(MTPchannels_GetParticipants(
		channel->inputChannel(),
		MTP_channelParticipantsRecent(),
		MTP_int(int(users->size())),
		MTP_int(kChannelPage),
		MTP_long(0)
	)).done([=](const MTPchannels_ChannelParticipants &result) {
		auto got = 0;
		result.match([&](const MTPDchannels_channelParticipants &data) {
			session->data().processUsers(data.vusers());
			for (const auto &p : data.vparticipants().v) {
				const auto id = ::Api::ChatParticipant(p, channel).id();
				if (peerIsUser(id)) {
					users->push_back(peerToUser(id).bare);
				}
				++got;
			}
		}, [](const MTPDchannels_channelParticipantsNotModified &) {});
		if (got >= kChannelPage && int(users->size()) < kMaxRecipients) {
			RequestChannelMembers(session, channel, users);
		} else {
			FinishRecipients(session, peer, std::move(*users));
		}
	}).fail([=] {
		// Not an admin of a channel, members hidden...: whoever was listed so far (or the cache).
		FinishRecipients(
			session,
			peer,
			users->empty()
				? std::nullopt
				: std::make_optional(std::move(*users)));
	}).send();
}

// The audience of a group/channel message: every member this account can see. Cached for a while.
void WithRecipients(
		not_null<Main::Session*> session,
		PeerId peer,
		Fn<void(std::vector<uint64>)> done) {
	auto &entry = StateFor(session).recipients[peer];
	if (entry.fetched && crl::now() - entry.fetched < kRecipientsTtl) {
		done(entry.users);
		return;
	}
	entry.waiting.push_back(std::move(done));
	if (entry.waiting.size() > 1) {
		return; // already asking
	}
	const auto data = session->data().peerLoaded(peer);
	if (const auto chat = data ? data->asChat() : nullptr) {
		session->api().request(MTPmessages_GetFullChat(
			chat->inputChat()
		)).done([=](const MTPmessages_ChatFull &result) {
			auto users = std::vector<uint64>();
			const auto &data = result.data();
			session->data().processUsers(data.vusers());
			data.vfull_chat().match([&](const MTPDchatFull &full) {
				full.vparticipants().match([&](
						const MTPDchatParticipants &list) {
					for (const auto &p : list.vparticipants().v) {
						p.match([&](const auto &data) {
							users.push_back(data.vuser_id().v);
						});
					}
				}, [](const MTPDchatParticipantsForbidden &) {});
			}, [](const auto &) {});
			FinishRecipients(session, peer, std::move(users));
		}).fail([=] {
			FinishRecipients(session, peer, std::nullopt);
		}).send();
	} else if (const auto channel = data ? data->asChannel() : nullptr) {
		RequestChannelMembers(
			session,
			channel,
			std::make_shared<std::vector<uint64>>());
	} else {
		FinishRecipients(session, peer, std::nullopt);
	}
}

void FetchUpdates(not_null<Main::Session*> session, const QString &token) {
	const auto after = StateFor(session).cursor;
	Api::Get(
		u"/v1/direct/updates?after=%1&limit=%2"_q.arg(after).arg(kPageLimit),
		token,
		crl::guard(session, [=](QJsonObject result, int code) {
			if (code != 200) {
				FinishSync(session);
				return;
			}
			ApplyUpdates(session, result.value(u"items"_q).toArray());
			auto &state = StateFor(session);
			const auto next = qint64(result.value(u"next"_q).toDouble());
			if (next > state.cursor) {
				state.cursor = next;
			}
			if (result.value(u"more"_q).toBool()) {
				FetchUpdates(session, token);
			} else {
				FinishSync(session);
			}
		}));
}

// ---- file transfer ----

[[nodiscard]] Outgoing *FindOutgoing(
		not_null<Main::Session*> session,
		const QString &clientId) {
	auto &outbox = StateFor(session).outbox;
	const auto i = ranges::find(outbox, clientId, &Outgoing::clientId);
	return (i != end(outbox)) ? &*i : nullptr;
}

// The server will never take it (gone from disk, too big): off the outbox and off the screen.
void DropOutgoing(
		not_null<Main::Session*> session,
		const QString &clientId,
		Str reason) {
	auto &state = StateFor(session);
	const auto i = ranges::find(state.outbox, clientId, &Outgoing::clientId);
	if (i != end(state.outbox)) {
		if (i->file) {
			ClearProgress(session, i->file->id);
		}
		state.outbox.erase(i);
		SaveOutbox(session);
	}
	state.gone.emplace(clientId);
	const auto j = state.byClientId.find(clientId);
	if (j != end(state.byClientId)) {
		const auto id = j->second;
		state.byClientId.erase(j);
		state.clientIdOf.remove(id);
		if (const auto item = session->data().message(id)) {
			item->destroy();
		}
	}
	Ui::Toast::Show(Tr(reason));
}

void ReleaseUpload(not_null<Main::Session*> session) {
	auto &state = StateFor(session);
	state.uploading = QString();
	state.uploadReply = nullptr;
}

void PutUpload(
		not_null<Main::Session*> session,
		const QString &clientId,
		const QString &url) {
	const auto entry = FindOutgoing(session, clientId);
	if (!entry) {
		ReleaseUpload(session);
		return;
	}
	const auto fileId = entry->file->id;
	const auto size = entry->file->size;
	StateFor(session).uploadReply = Api::PutFile(
		url,
		entry->path,
		size,
		crl::guard(session, [=](int64 sent) {
			SetProgress(session, fileId, sent, size);
		}),
		crl::guard(session, [=](int code) {
			ReleaseUpload(session);
			const auto entry = FindOutgoing(session, clientId);
			if (!entry) {
				ClearProgress(session, fileId);
				return; // deleted while uploading
			} else if (code < 200 || code >= 300) {
				LOG(("Svipe Direct: file upload failed, code %1").arg(code));
				if (!QFileInfo::exists(entry->path)) {
					DropOutgoing(session, clientId, Str::DirectFileMissing);
				}
				return; // retried on the next tick with a fresh URL
			}
			entry->uploaded = true;
			SaveOutbox(session);
			ClearProgress(session, fileId);
			Sync(session);
		}));
}

void RequestUploadSlot(
		not_null<Main::Session*> session,
		const QString &clientId) {
	Auth::EnsureToken(session, crl::guard(session, [=](QString token) {
		const auto entry = FindOutgoing(session, clientId);
		if (token.isEmpty() || !entry) {
			ReleaseUpload(session);
			return;
		}
		auto request = QJsonObject{
			{ u"file_id"_q, entry->file->id },
			{ u"size"_q, double(entry->file->size) },
		};
		AddAddress(request, entry->peer);
		Api::Post(
			u"/v1/direct/files"_q,
			request,
			token,
			crl::guard(session, [=](QJsonObject result, int code) {
				auto &state = StateFor(session);
				const auto url = result.value(u"url"_q).toString();
				if (code == 200 && !url.isEmpty()) {
					PutUpload(session, clientId, url);
					return;
				}
				ReleaseUpload(session);
				if (code == 413 || code == 400 || code == 409) {
					DropOutgoing(session, clientId, Str::DirectFileTooBig);
				} else if (code == 429
					&& !state.quotaWarned.contains(clientId)) {
					state.quotaWarned.emplace(clientId);
					Ui::Toast::Show(Tr(Str::DirectFileQuota));
				}
			}));
	}));
}

// One upload at a time, in outbox order: hash (off the main thread), slot, PUT. The message itself
// goes out through the ordinary /send once the bytes are there.
void Upload(not_null<Main::Session*> session, const QString &clientId) {
	auto &state = StateFor(session);
	const auto entry = FindOutgoing(session, clientId);
	if (!state.uploading.isEmpty() || !entry || !entry->file) {
		return;
	}
	state.uploading = clientId;
	if (!entry->file->sha256.isEmpty()) {
		RequestUploadSlot(session, clientId);
		return;
	}
	const auto path = entry->path;
	const auto size = entry->file->size;
	crl::async([=] {
		const auto sha256 = HashFile(path, size);
		crl::on_main(session, [=] {
			const auto entry = FindOutgoing(session, clientId);
			if (!entry) {
				ReleaseUpload(session);
				return;
			} else if (sha256.isEmpty()) {
				ReleaseUpload(session);
				DropOutgoing(session, clientId, Str::DirectFileMissing);
				return;
			}
			entry->file->sha256 = sha256;
			StateFor(session).files[entry->file->id].sha256 = sha256;
			SaveOutbox(session);
			RequestUploadSlot(session, clientId);
		});
	});
}

void FinishDownload(
		not_null<Main::Session*> session,
		const QString &fileId) {
	StateFor(session).downloads.remove(fileId);
	ClearProgress(session, fileId);
}

void Download(
		not_null<Main::Session*> session,
		const QString &fileId,
		const QString &toFile) {
	auto &state = StateFor(session);
	const auto i = state.files.find(fileId);
	if (i == end(state.files) || state.downloads.contains(fileId)) {
		return;
	}
	const auto info = i->second;
	state.downloads.emplace(fileId, nullptr);
	SetProgress(session, fileId, 0, info.size);
	Auth::EnsureToken(session, crl::guard(session, [=](QString token) {
		if (token.isEmpty() || !StateFor(session).downloads.contains(fileId)) {
			FinishDownload(session, fileId);
			return;
		}
		Api::Get(
			u"/v1/direct/files/"_q + fileId,
			token,
			crl::guard(session, [=](QJsonObject result, int code) {
				auto &state = StateFor(session);
				const auto url = result.value(u"url"_q).toString();
				if (!state.downloads.contains(fileId)) {
					return; // cancelled
				} else if (code != 200 || url.isEmpty()) {
					LOG(("Svipe Direct: file url failed, code %1").arg(code));
					FinishDownload(session, fileId);
					return;
				}
				const auto directory = toFile.isEmpty()
					? DownloadDirectory(session)
					: (QFileInfo(toFile).absolutePath() + '/');
				const auto part = directory + '.' + fileId + u".svipe-part"_q;
				state.downloads[fileId] = Api::GetToFile(
					url,
					part,
					crl::guard(session, [=](int64 received) {
						SetProgress(session, fileId, received, info.size);
					}),
					crl::guard(session, [=](
							int code,
							QString sha256,
							int64 written) {
						const auto ok = (code == 200)
							&& (written == info.size)
							&& (info.sha256.isEmpty() || sha256 == info.sha256);
						if (!ok) {
							QFile::remove(part);
							LOG(("Svipe Direct: file download failed, "
								"code %1, size %2 of %3, hash %4"
								).arg(code
								).arg(written
								).arg(info.size
								).arg(Logs::b(sha256 == info.sha256)));
							if (code == 200 && written == info.size) {
								Ui::Toast::Show(Tr(Str::DirectFileCorrupt));
							}
							FinishDownload(session, fileId);
							return;
						}
						auto target = toFile;
						if (target.isEmpty()) {
							target = UniquePath(directory, info.name);
						} else {
							QFile::remove(target);
						}
						if (!QFile::rename(part, target)) {
							QFile::remove(part);
							FinishDownload(session, fileId);
							return;
						}
						Platform::File::PostprocessDownloaded(target);
						RememberPath(session, fileId, target);
						FinishDownload(session, fileId);
						AttachLocal(session, fileId);
					}));
			}));
	}));
}

void PostOutgoing(
	not_null<Main::Session*> session,
	const QString &token,
	const QString &clientId,
	const QJsonObject &request,
	Fn<void()> next);

void FlushOutbox(
		not_null<Main::Session*> session,
		const QString &token,
		Fn<void()> next) {
	auto &state = StateFor(session);
	if (state.outbox.empty()) {
		next();
		return;
	}
	const auto entry = state.outbox.front();
	if (entry.file && !entry.uploaded) {
		// The bytes first; the messages behind it wait, so the order stays.
		Upload(session, entry.clientId);
		next();
		return;
	}
	auto request = QJsonObject{
		{ u"client_id"_q, entry.clientId },
		{ u"body_b64"_q, QString::fromLatin1(WireBody(entry).toBase64()) },
	};
	AddAddress(request, entry.peer);
	if (ChatIdOf(entry.peer)) {
		WithRecipients(session, entry.peer, crl::guard(session, [=](
				std::vector<uint64> users) {
			auto list = QJsonArray();
			for (const auto id : users) {
				list.push_back(double(id));
			}
			auto copy = request;
			copy.insert(u"recipients"_q, list);
			PostOutgoing(session, token, entry.clientId, copy, next);
		}));
	} else {
		PostOutgoing(session, token, entry.clientId, request, next);
	}
}

void PostOutgoing(
		not_null<Main::Session*> session,
		const QString &token,
		const QString &clientId,
		const QJsonObject &request,
		Fn<void()> next) {
	struct {
		QString clientId;
	} entry{ clientId };
	Api::Post(
		u"/v1/direct/send"_q,
		request,
		token,
		crl::guard(session, [=](QJsonObject, int code) {
			auto &state = StateFor(session);
			if (code == 200 || code == 400 || code == 413) {
				// Delivered, or the server will never take it: stop retrying either way.
				const auto i = ranges::find(
					state.outbox,
					entry.clientId,
					&Outgoing::clientId);
				if (i != end(state.outbox)) {
					state.outbox.erase(i);
				}
				SaveOutbox(session);
				FlushOutbox(session, token, next);
			} else {
				next(); // offline / 429 / 5xx: keep the order, retry next tick
			}
		}));
}

void Sync(not_null<Main::Session*> session) {
	auto &state = StateFor(session);
	if (state.syncing) {
		state.again = true;
		return;
	}
	state.syncing = true;
	Auth::EnsureToken(session, crl::guard(session, [=](QString token) {
		if (token.isEmpty()) {
			FinishSync(session);
			return;
		}
		FlushOutbox(session, token, crl::guard(session, [=] {
			FetchUpdates(session, token);
		}));
	}));
}

void Enqueue(
		not_null<History*> history,
		const TextWithEntities &text,
		const QString &replyClientId,
		const std::optional<Fwd> &fwd) {
	const auto session = &history->session();
	const auto clientId = NewClientId();
	Show(
		history,
		clientId,
		AuthorFor(history),
		true,
		base::unixtime::now(),
		text,
		replyClientId,
		fwd);
	StateFor(session).outbox.push_back({
		.peer = history->peer->id,
		.clientId = clientId,
		.body = EncodeBody(text, replyClientId, fwd),
		.date = base::unixtime::now(),
	});
	SaveOutbox(session);
	Sync(session);
}

void EnqueueFile(
		not_null<History*> history,
		const QString &path,
		FileInfo file,
		const TextWithEntities &caption,
		const QString &replyClientId,
		const std::optional<Fwd> &fwd) {
	const auto session = &history->session();
	const auto clientId = NewClientId();
	const auto date = base::unixtime::now();
	file.id = NewClientId();
	Show(
		history,
		clientId,
		AuthorFor(history),
		true,
		date,
		caption,
		replyClientId,
		fwd,
		file,
		path);
	SetProgress(session, file.id, 0, file.size);
	StateFor(session).outbox.push_back({
		.peer = history->peer->id,
		.clientId = clientId,
		.body = EncodeBody(caption, replyClientId, fwd),
		.date = date,
		.file = file,
		.path = path,
	});
	SaveOutbox(session);
	Sync(session);
}

[[nodiscard]] QString FileIdOf(not_null<const HistoryItem*> item) {
	const auto media = item->media();
	const auto document = media ? media->document() : nullptr;
	if (!document) {
		return QString();
	}
	const auto i = States.find(&item->history()->session());
	if (i == end(States)) {
		return QString();
	}
	const auto &map = i->second->fileOfDocument;
	const auto j = map.find(document->id);
	return (j != end(map)) ? j->second : QString();
}

[[nodiscard]] QImage MarkImage(int size, const QColor &color) {
	static auto cache = base::flat_map<std::pair<int, QRgb>, QImage>();
	const auto ratio = style::DevicePixelRatio();
	const auto key = std::make_pair(size * ratio, color.rgba());
	if (const auto i = cache.find(key); i != end(cache)) {
		return i->second;
	}
	auto image = QImage(
		QSize(size, size) * ratio,
		QImage::Format_ARGB32_Premultiplied);
	image.fill(Qt::transparent);
	image.setDevicePixelRatio(ratio);
	{
		auto p = QPainter(&image);
		p.setRenderHint(QPainter::Antialiasing);
		auto renderer = QSvgRenderer(kMarkSvg);
		renderer.render(&p, QRectF(0, 0, size, size));
		p.setCompositionMode(QPainter::CompositionMode_SourceIn);
		p.fillRect(QRect(0, 0, size, size), color);
	}
	cache.emplace(key, image);
	return image;
}

[[nodiscard]] int MarkSize() {
	return st::msgDateFont->ascent - st::lineWidth;
}

} // namespace

void Start(not_null<Main::Session*> session) {
	auto &state = StateFor(session);
	LoadOutbox(session);
	LoadPaths(session);
	base::timer_each(
		kPollInterval
	) | rpl::on_next([=] {
		Sync(session);
	}, state.lifetime);
	Sync(session);
}

void OnChatOpened(not_null<History*> history) {
	if (CanSendTo(history->peer)) {
		Sync(&history->session());
	}
}

bool CanSendTo(not_null<PeerData*> peer) {
	if (const auto user = peer->asUser()) {
		// Saved Messages too: the server keeps one row, from = to = me.
		return !user->isBot()
			&& !user->isServiceUser()
			&& !user->isInaccessible();
	} else if (const auto chat = peer->asChat()) {
		return chat->amIn() && !chat->isDeactivated();
	} else if (const auto channel = peer->asChannel()) {
		// Any group; a channel only where this account can post.
		return channel->isMegagroup()
			? channel->amIn()
			: channel->canPostMessages();
	}
	return false;
}

bool IsDirect(not_null<const HistoryItem*> item) {
	const auto session = &item->history()->session();
	const auto i = States.find(session);
	return (i != end(States))
		&& i->second->clientIdOf.contains(item->fullId());
}

void Send(
		not_null<History*> history,
		TextWithEntities text,
		HistoryItem *replyTo) {
	if (!CanSendTo(history->peer) || text.text.isEmpty()) {
		return;
	}
	auto replyClientId = QString();
	if (replyTo) {
		const auto &state = StateFor(&history->session());
		const auto i = state.clientIdOf.find(replyTo->fullId());
		if (i != end(state.clientIdOf)) {
			replyClientId = i->second;
		}
	}
	Enqueue(history, text, replyClientId, std::nullopt);
}

void Forward(
		not_null<History*> to,
		not_null<HistoryItem*> item,
		bool dropAuthor) {
	if (!CanSendTo(to->peer)) {
		Ui::Toast::Show(Tr(Str::DirectForwardOnlyPrivate));
		return;
	}
	const auto text = item->originalText();
	const auto fileId = FileIdOf(item);
	if (text.text.isEmpty() && fileId.isEmpty()) {
		return;
	}
	auto fwd = std::optional<Fwd>();
	if (!dropAuthor) {
		if (const auto forwarded = item->Get<HistoryMessageForwarded>()) {
			fwd = Fwd{
				.from = forwarded->originalSender
					? forwarded->originalSender->id
					: PeerId(),
				.name = forwarded->originalHiddenSenderInfo
					? forwarded->originalHiddenSenderInfo->name
					: QString(),
				.date = forwarded->originalDate,
			};
		} else {
			fwd = Fwd{ .from = item->from()->id, .date = item->date() };
		}
	}
	if (!fileId.isEmpty()) {
		// Re-uploaded from this computer under a new id: a file id belongs to one pair of users.
		const auto session = &item->history()->session();
		const auto &state = StateFor(session);
		const auto info = state.files.find(fileId);
		const auto path = item->media()->document()->filepath(true);
		if (info == end(state.files)) {
			return;
		} else if (path.isEmpty()) {
			Download(session, fileId, QString());
			Ui::Toast::Show(Tr(Str::DirectFileDownloadFirst));
			return;
		}
		EnqueueFile(to, path, info->second, text, QString(), fwd);
		return;
	}
	Enqueue(to, text, QString(), fwd);
}

void SendFiles(
		not_null<History*> history,
		std::vector<LocalFile> files,
		TextWithEntities caption,
		HistoryItem *replyTo) {
	if (!CanSendTo(history->peer) || files.empty()) {
		return;
	}
	const auto session = &history->session();
	auto replyClientId = QString();
	if (replyTo) {
		const auto &state = StateFor(session);
		const auto i = state.clientIdOf.find(replyTo->fullId());
		if (i != end(state.clientIdOf)) {
			replyClientId = i->second;
		}
	}
	for (auto i = 0, count = int(files.size()); i != count; ++i) {
		auto &local = files[i];
		auto path = local.path;
		auto name = SafeFileName(local.name.isEmpty()
			? QFileInfo(path).fileName()
			: local.name);
		if (QFileInfo(name).suffix().isEmpty() && !local.mime.isEmpty()) {
			const auto patterns = Core::MimeTypeForName(local.mime).globPatterns();
			if (!patterns.isEmpty() && patterns.front().startsWith(u"*."_q)) {
				name += patterns.front().mid(1);
			}
		}
		if (path.isEmpty()) {
			// Pasted, not on disk: keep a copy with the Svipe data, the upload reads from disk.
			if (local.content.isEmpty()) {
				continue;
			}
			const auto directory = cWorkingDir()
				+ u"tdata/svipe/direct_out/"_q
				+ NewClientId()
				+ '/';
			QDir().mkpath(directory);
			path = directory + name;
			auto file = QFile(path);
			if (!file.open(QIODevice::WriteOnly)
				|| file.write(local.content) != local.content.size()) {
				continue;
			}
		}
		const auto info = QFileInfo(path);
		const auto size = info.size();
		if (!info.isFile() || size <= 0) {
			Ui::Toast::Show(Tr(Str::DirectFileMissing));
			continue;
		} else if (size > kMaxFileSize) {
			Ui::Toast::Show(Tr(Str::DirectFileTooBig));
			continue;
		}
		auto mime = local.mime.trimmed().toLower();
		if (mime.isEmpty()) {
			mime = Core::MimeTypeForFile(info).name();
		}
		// The caption goes with the last file, as Telegram does for a group of files.
		const auto last = (i + 1 == count);
		EnqueueFile(
			history,
			info.absoluteFilePath(),
			FileInfo{
				.name = name,
				.size = size,
				.mime = mime.isEmpty() ? u"application/octet-stream"_q : mime,
			},
			last ? caption : TextWithEntities(),
			replyClientId,
			std::nullopt);
	}
}

bool IsFile(not_null<const DocumentData*> document) {
	const auto i = States.find(&document->session());
	return (i != end(States))
		&& i->second->fileOfDocument.contains(document->id);
}

bool HandleSave(not_null<DocumentData*> document, const QString &toFile) {
	if (!IsFile(document)) {
		return false;
	}
	const auto session = &document->session();
	const auto fileId = StateFor(session).fileOfDocument[document->id];
	const auto path = document->filepath(true);
	if (path.isEmpty()) {
		Download(session, fileId, toFile);
	} else if (!toFile.isEmpty()
		&& QFileInfo(toFile).absoluteFilePath()
			!= QFileInfo(path).absoluteFilePath()) {
		QFile::remove(toFile);
		if (QFile::copy(path, toFile)) {
			Platform::File::PostprocessDownloaded(toFile);
		}
	}
	return true;
}

bool CancelDownload(not_null<HistoryItem*> item) {
	const auto fileId = FileIdOf(item);
	if (fileId.isEmpty()) {
		return false;
	}
	const auto session = &item->history()->session();
	auto &downloads = StateFor(session).downloads;
	const auto i = downloads.find(fileId);
	if (i == end(downloads)) {
		return false;
	}
	const auto reply = i->second;
	FinishDownload(session, fileId);
	if (reply) {
		reply->abort();
	}
	return true;
}

void OnDelete(not_null<HistoryItem*> item) {
	const auto session = &item->history()->session();
	auto &state = StateFor(session);
	const auto i = state.clientIdOf.find(item->fullId());
	if (i == end(state.clientIdOf)) {
		return;
	}
	const auto clientId = i->second;
	state.clientIdOf.erase(i);
	state.byClientId.remove(clientId);
	state.gone.emplace(clientId);
	const auto fileId = FileIdOf(item);
	if (!fileId.isEmpty()) {
		if (const auto i = state.downloads.find(fileId); i != end(state.downloads)) {
			const auto reply = i->second;
			FinishDownload(session, fileId);
			if (reply) {
				reply->abort();
			}
		}
		ClearProgress(session, fileId);
	}
	const auto pending = ranges::find(
		state.outbox,
		clientId,
		&Outgoing::clientId);
	if (pending != end(state.outbox)) {
		if (state.uploading == clientId && state.uploadReply) {
			state.uploadReply->abort();
		}
		state.outbox.erase(pending); // never left this computer
		SaveOutbox(session);
		return;
	}
	if (item->out()) {
		Auth::EnsureToken(session, [=](QString token) {
			if (!token.isEmpty()) {
				Api::Delete(
					u"/v1/direct/messages/"_q + clientId,
					token,
					[](QJsonObject, int) {});
			}
		});
	}
}

bool ApkOnly(not_null<Main::Session*> session) {
	const auto value = Storage::Get(session, kApkOnlyKey);
	return value.isBool() ? value.toBool() : true;
}

bool IsApk(const QString &name, const QString &mime) {
	if (mime.trimmed().compare(
			u"application/vnd.android.package-archive"_q,
			Qt::CaseInsensitive) == 0) {
		return true;
	}
	const auto suffix = QFileInfo(name.trimmed()).suffix().toLower();
	return (suffix == u"apk"_q)
		|| (suffix == u"apks"_q)
		|| (suffix == u"xapk"_q)
		|| (suffix == u"apkm"_q);
}

namespace {

[[nodiscard]] DocumentData *TelegramDocument(not_null<const HistoryItem*> item) {
	const auto media = item->media();
	const auto document = media ? media->document() : nullptr;
	return (document && !IsFile(document)) ? document : nullptr;
}

[[nodiscard]] bool IsApkDocument(not_null<DocumentData*> document) {
	return IsApk(document->filename(), document->mimeString());
}

void ApkBlocked() {
	Ui::Toast::Show(Tr(Str::DirectApkBlocked));
}

[[nodiscard]] TextWithEntities FromTags(const TextWithTags &text) {
	return {
		text.text,
		TextUtilities::ConvertTextTagsToEntities(text.tags),
	};
}

[[nodiscard]] QString ReplyClientIdFor(
		not_null<Main::Session*> session,
		FullMsgId replyTo) {
	const auto &state = StateFor(session);
	const auto i = state.clientIdOf.find(replyTo);
	return (i != end(state.clientIdOf)) ? i->second : QString();
}

// A document on Telegram's servers, sent via Svipe: from the local copy, downloaded first if needed
// (that is a Telegram download into the download folder, as a click on it would do).
void SendTelegramDocument(
		not_null<History*> to,
		not_null<DocumentData*> document,
		Data::FileOrigin origin,
		TextWithEntities caption,
		std::optional<Fwd> fwd) {
	const auto session = &to->session();
	if (document->size > kMaxFileSize) {
		Ui::Toast::Show(Tr(Str::DirectFileTooBig));
		return;
	}
	const auto send = [=](const QString &path) {
		const auto info = QFileInfo(path);
		const auto name = document->filename().isEmpty()
			? info.fileName()
			: document->filename();
		const auto mime = document->mimeString().isEmpty()
			? u"application/octet-stream"_q
			: document->mimeString();
		EnqueueFile(
			to,
			info.absoluteFilePath(),
			FileInfo{
				.name = SafeFileName(name),
				.size = info.size(),
				.mime = mime,
			},
			caption,
			QString(),
			fwd);
	};
	if (const auto path = document->filepath(true); !path.isEmpty()) {
		send(path);
		return;
	}
	Ui::Toast::Show(Tr(Str::DirectApkPreparing));
	auto &state = StateFor(session);
	const auto key = ++state.apkWaitKey;
	const auto handled = std::make_shared<bool>(false);
	const auto finished = [=] {
		if (std::exchange(*handled, true)) {
			return;
		}
		const auto path = document->filepath(true);
		if (path.isEmpty()) {
			Ui::Toast::Show(Tr(Str::DirectFileMissing));
		} else {
			send(path);
		}
		crl::on_main(session, [=] {
			StateFor(session).apkWaits.remove(key);
		});
	};
	session->data().documentLoadProgress(
	) | rpl::filter([=](not_null<DocumentData*> d) {
		return (d == document) && !document->loading();
	}) | rpl::on_next([=] {
		finished();
	}, state.apkWaits[key]);
	const auto name = document->filename().isEmpty()
		? u"file.apk"_q
		: SafeFileName(document->filename());
	document->save(origin, UniquePath(DownloadDirectory(session), name));
	if (!document->loading()) {
		finished(); // answered at once (from memory), or it could not start
	}
}

} // namespace

bool IsApkItem(not_null<const HistoryItem*> item) {
	const auto document = TelegramDocument(item);
	return document && IsApkDocument(document);
}

void DivertApkFiles(
		not_null<History*> history,
		std::vector<Ui::PreparedFile> &files,
		FullMsgId replyTo,
		bool special) {
	const auto session = &history->session();
	if (!ApkOnly(session)) {
		return;
	}
	const auto apk = [](const Ui::PreparedFile &file) {
		return IsApk(
			file.displayName.isEmpty()
				? QFileInfo(file.path).fileName()
				: file.displayName,
			file.information ? file.information->filemime : QString());
	};
	if (ranges::none_of(files, apk)) {
		return;
	}
	const auto svipe = !special && CanSendTo(history->peer);
	if (!svipe) {
		ApkBlocked();
	}
	const auto replyItem = session->data().message(replyTo);
	for (auto i = begin(files); i != end(files);) {
		if (!apk(*i)) {
			++i;
			continue;
		}
		if (svipe) {
			auto local = std::vector<LocalFile>();
			local.push_back({
				.path = i->path,
				.name = i->displayName,
				.mime = i->information ? i->information->filemime : QString(),
				.content = i->path.isEmpty() ? i->content : QByteArray(),
			});
			SendFiles(history, std::move(local), FromTags(i->caption), replyItem);
		}
		i = files.erase(i);
	}
	LOG(("Svipe Direct: APK files taken from a Telegram send, via Svipe %1"
		).arg(Logs::b(svipe)));
}

bool InterceptUpload(
		not_null<Main::Session*> session,
		const std::shared_ptr<FilePrepareResult> &file) {
	if (!ApkOnly(session) || !IsApk(file->filename, file->filemime)) {
		return false;
	}
	const auto history = session->data().history(file->to.peer);
	const auto special = file->to.replaceMediaOf
		|| file->to.options.scheduled
		|| file->to.options.shortcutId
		|| file->to.options.welcomeTemplate;
	LOG(("Svipe Direct: APK upload stopped before Telegram"));
	if (special || !CanSendTo(history->peer)) {
		ApkBlocked();
		return true;
	}
	auto local = std::vector<LocalFile>();
	local.push_back({
		.path = file->filepath,
		.name = file->filename,
		.mime = file->filemime,
		.content = file->filepath.isEmpty() ? file->content : QByteArray(),
	});
	SendFiles(
		history,
		std::move(local),
		FromTags(file->caption),
		session->data().message(file->to.replyTo.messageId));
	return true;
}

bool DivertApkDocument(
		not_null<History*> history,
		not_null<DocumentData*> document,
		const TextWithTags &caption,
		bool special) {
	const auto session = &history->session();
	if (!ApkOnly(session) || IsFile(document) || !IsApkDocument(document)) {
		return false;
	} else if (special || !CanSendTo(history->peer)) {
		ApkBlocked();
		return true;
	}
	SendTelegramDocument(
		history,
		document,
		Data::FileOrigin(),
		FromTags(caption),
		std::nullopt);
	return true;
}

bool DivertApkForward(
		not_null<History*> to,
		not_null<HistoryItem*> item,
		bool dropAuthor,
		bool dropCaption) {
	if (!ApkOnly(&to->session()) || !IsApkItem(item)) {
		return false;
	} else if (!CanSendTo(to->peer)) {
		ApkBlocked();
		return true;
	}
	auto fwd = std::optional<Fwd>();
	if (!dropAuthor) {
		if (const auto forwarded = item->Get<HistoryMessageForwarded>()) {
			fwd = Fwd{
				.from = forwarded->originalSender
					? forwarded->originalSender->id
					: PeerId(),
				.name = forwarded->originalHiddenSenderInfo
					? forwarded->originalHiddenSenderInfo->name
					: QString(),
				.date = forwarded->originalDate,
			};
		} else {
			fwd = Fwd{ .from = item->from()->id, .date = item->date() };
		}
	}
	SendTelegramDocument(
		to,
		TelegramDocument(item),
		item->fullId(),
		dropCaption ? TextWithEntities() : item->originalText(),
		fwd);
	return true;
}

void BuildSettings(::Settings::Builder::SectionBuilder &builder) {
	const auto session = builder.session();
	builder.addSkip();
	builder.addSubsectionTitle({
		.id = u"privacy/svipe_direct"_q,
		.title = TrValue(Str::DirectSettingsTitle),
		.keywords = { u"apk"_q, u"svipe"_q, u"android"_q },
	});
	const auto button = builder.addButton({
		.id = u"privacy/svipe_apk_only"_q,
		.title = TrValue(Str::DirectApkOnly),
		.st = &st::settingsButtonNoIcon,
		.toggled = rpl::single(ApkOnly(session)),
		.keywords = { u"apk"_q, u"svipe"_q, u"android"_q },
	});
	if (button) {
		button->toggledChanges(
		) | rpl::on_next([=](bool value) {
			Storage::Set(session, kApkOnlyKey, value);
		}, button->lifetime());
	}
	builder.addSkip();
	builder.addDividerText(TrValue(Str::DirectApkOnlyAbout));
}

int MarkWidth() {
	return MarkSize() + st::msgDateFont->spacew;
}

void PaintMark(QPainter &p, int left, int top, const QColor &color) {
	const auto size = MarkSize();
	p.drawImage(
		QPoint(left, top + (st::msgDateFont->height - size) / 2),
		MarkImage(size, color));
}

QString SendLabel() {
	return Tr(Str::DirectSend);
}

QString MenuHint() {
	return Tr(Str::DirectMenuHint);
}

} // namespace Svipe::Direct
