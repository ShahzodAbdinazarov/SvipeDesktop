/*
Svipe Desktop — Svipe additions to Telegram Desktop.

A small JSON client for the Svipe backend (the Android app's SvipeApi.java). Every call answers on
the main thread exactly once: the parsed object (empty when the body was not JSON) and the HTTP code
(0 when the request never got an answer).
*/
#pragma once

#include <QtCore/QJsonObject>
#include <QtCore/QPointer>
#include <QtCore/QString>

class QNetworkReply;

namespace Svipe::Api {

using Done = Fn<void(QJsonObject result, int code)>;

void Get(const QString &path, const QString &token, Done done);
void Put(
	const QString &path,
	const QJsonObject &body,
	const QString &token,
	Done done);
void Post(
	const QString &path,
	const QJsonObject &body,
	const QString &token,
	Done done);
void Patch(
	const QString &path,
	const QJsonObject &body,
	const QString &token,
	Done done);
void Delete(const QString &path, const QString &token, Done done);

// Raw bytes to / from a presigned storage URL (absolute, or relative to the Svipe server for the
// dev "local" blob store). No Svipe token: the signature in the URL is the authorization.
void PutBytes(
	const QString &url,
	const QByteArray &bytes,
	const QString &contentType,
	Fn<void(int code)> done);
void GetBytes(const QString &url, Fn<void(QByteArray bytes, int code)> done);

// A file streamed from disk to a presigned storage URL (PUT), never held in memory whole. The reply
// can be aborted; `done` still runs once (code 0 when aborted or unreachable).
QPointer<QNetworkReply> PutFile(
	const QString &url,
	const QString &path,
	int64 size,
	Fn<void(int64 sent)> progress,
	Fn<void(int code)> done);

// A presigned GET streamed to `path` (truncated first), hashed with SHA-256 on the way. `done` gets
// the HTTP code (0 when the request or a disk write failed), the lowercase hex digest and the bytes
// written.
QPointer<QNetworkReply> GetToFile(
	const QString &url,
	const QString &path,
	Fn<void(int64 received)> progress,
	Fn<void(int code, QString sha256, int64 written)> done);

// Raw bytes to a Svipe endpoint, with the token: a voice note to /v1/stt. JSON answer, as Post.
void PostBytes(
	const QString &path,
	const QByteArray &bytes,
	const QString &contentType,
	const QString &token,
	Done done);

} // namespace Svipe::Api
