/*
Svipe Desktop — Svipe additions to Telegram Desktop.
*/
#include "svipe/svipe_api.h"

#include "svipe/svipe_config.h"

#include <QtCore/QCryptographicHash>
#include <QtCore/QFile>
#include <QtCore/QJsonDocument>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>

namespace Svipe::Api {
namespace {

constexpr auto kTimeoutMs = 15000;

QNetworkAccessManager &Manager() {
	static auto result = QNetworkAccessManager();
	return result;
}

QNetworkRequest Request(const QString &path, const QString &token) {
	auto result = QNetworkRequest(QUrl(BaseUrl() + path));
	result.setHeader(
		QNetworkRequest::ContentTypeHeader,
		u"application/json"_q);
	if (!token.isEmpty()) {
		result.setRawHeader("Authorization", "Bearer " + token.toUtf8());
	}
	result.setTransferTimeout(kTimeoutMs);
	return result;
}

void Finish(QNetworkReply *reply, Done done) {
	QObject::connect(reply, &QNetworkReply::finished, [=] {
		const auto code = reply->attribute(
			QNetworkRequest::HttpStatusCodeAttribute).toInt();
		const auto document = QJsonDocument::fromJson(reply->readAll());
		reply->deleteLater();
		if (done) {
			done(document.isObject() ? document.object() : QJsonObject(), code);
		}
	});
}

QByteArray Serialize(const QJsonObject &body) {
	return QJsonDocument(body).toJson(QJsonDocument::Compact);
}

} // namespace

void Get(const QString &path, const QString &token, Done done) {
	Finish(Manager().get(Request(path, token)), std::move(done));
}

void Put(
		const QString &path,
		const QJsonObject &body,
		const QString &token,
		Done done) {
	Finish(
		Manager().put(Request(path, token), Serialize(body)),
		std::move(done));
}

void Post(
		const QString &path,
		const QJsonObject &body,
		const QString &token,
		Done done) {
	Finish(
		Manager().post(Request(path, token), Serialize(body)),
		std::move(done));
}

void PutBytes(
		const QString &url,
		const QByteArray &bytes,
		const QString &contentType,
		Fn<void(int code)> done) {
	auto request = QNetworkRequest(QUrl(url.startsWith('/') ? (BaseUrl() + url) : url));
	request.setHeader(QNetworkRequest::ContentTypeHeader, contentType);
	request.setTransferTimeout(4 * kTimeoutMs);
	const auto reply = Manager().put(request, bytes);
	QObject::connect(reply, &QNetworkReply::finished, [=] {
		const auto code = reply->attribute(
			QNetworkRequest::HttpStatusCodeAttribute).toInt();
		reply->deleteLater();
		if (done) {
			done(code);
		}
	});
}

void GetBytes(const QString &url, Fn<void(QByteArray bytes, int code)> done) {
	auto request = QNetworkRequest(QUrl(url.startsWith('/') ? (BaseUrl() + url) : url));
	request.setTransferTimeout(4 * kTimeoutMs);
	const auto reply = Manager().get(request);
	QObject::connect(reply, &QNetworkReply::finished, [=] {
		const auto code = reply->attribute(
			QNetworkRequest::HttpStatusCodeAttribute).toInt();
		auto bytes = reply->readAll();
		reply->deleteLater();
		if (done) {
			done(std::move(bytes), code);
		}
	});
}

QPointer<QNetworkReply> PutFile(
		const QString &url,
		const QString &path,
		int64 size,
		Fn<void(int64 sent)> progress,
		Fn<void(int code)> done) {
	const auto file = new QFile(path);
	if (!file->open(QIODevice::ReadOnly) || file->size() != size) {
		delete file;
		if (done) {
			done(0);
		}
		return nullptr;
	}
	auto request = QNetworkRequest(QUrl(url.startsWith('/') ? (BaseUrl() + url) : url));
	request.setHeader(
		QNetworkRequest::ContentTypeHeader,
		u"application/octet-stream"_q);
	request.setHeader(QNetworkRequest::ContentLengthHeader, size);
	// An inactivity limit, not a total one: a 2 GB upload may take an hour on a slow line.
	request.setTransferTimeout(4 * kTimeoutMs);
	const auto reply = Manager().put(request, file);
	file->setParent(reply);
	if (progress) {
		QObject::connect(reply, &QNetworkReply::uploadProgress, [=](
				qint64 sent,
				qint64) {
			progress(sent);
		});
	}
	QObject::connect(reply, &QNetworkReply::finished, [=] {
		const auto code = (reply->error() == QNetworkReply::OperationCanceledError)
			? 0
			: reply->attribute(
				QNetworkRequest::HttpStatusCodeAttribute).toInt();
		reply->deleteLater();
		if (done) {
			done(code);
		}
	});
	return reply;
}

QPointer<QNetworkReply> GetToFile(
		const QString &url,
		const QString &path,
		Fn<void(int64 received)> progress,
		Fn<void(int code, QString sha256, int64 written)> done) {
	const auto file = std::make_shared<QFile>(path);
	if (!file->open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		if (done) {
			done(0, QString(), 0);
		}
		return nullptr;
	}
	auto request = QNetworkRequest(QUrl(url.startsWith('/') ? (BaseUrl() + url) : url));
	request.setTransferTimeout(4 * kTimeoutMs);
	const auto reply = Manager().get(request);
	const auto hash = std::make_shared<QCryptographicHash>(
		QCryptographicHash::Sha256);
	const auto written = std::make_shared<int64>(0);
	const auto failed = std::make_shared<bool>(false);
	const auto drain = [=] {
		const auto bytes = reply->readAll();
		if (bytes.isEmpty() || *failed) {
			return;
		}
		if (file->write(bytes) != bytes.size()) {
			*failed = true;
			reply->abort();
			return;
		}
		hash->addData(bytes);
		*written += bytes.size();
	};
	QObject::connect(reply, &QNetworkReply::readyRead, [=] {
		const auto code = reply->attribute(
			QNetworkRequest::HttpStatusCodeAttribute).toInt();
		if (code != 200) {
			return; // an error page, not the file
		}
		drain();
		if (progress) {
			progress(*written);
		}
	});
	QObject::connect(reply, &QNetworkReply::finished, [=] {
		auto code = reply->attribute(
			QNetworkRequest::HttpStatusCodeAttribute).toInt();
		if (code == 200 && reply->error() == QNetworkReply::NoError) {
			drain();
		}
		if (*failed
			|| !file->flush()
			|| reply->error() != QNetworkReply::NoError) {
			code = 0;
		}
		file->close();
		reply->deleteLater();
		if (done) {
			done(code, QString::fromLatin1(hash->result().toHex()), *written);
		}
	});
	return reply;
}

void PostBytes(
		const QString &path,
		const QByteArray &bytes,
		const QString &contentType,
		const QString &token,
		Done done) {
	auto request = Request(path, token);
	request.setHeader(QNetworkRequest::ContentTypeHeader, contentType);
	// The provider takes a few seconds per voice note; the upload itself is small.
	request.setTransferTimeout(8 * kTimeoutMs);
	Finish(Manager().post(request, bytes), std::move(done));
}

void Patch(
		const QString &path,
		const QJsonObject &body,
		const QString &token,
		Done done) {
	Finish(
		Manager().sendCustomRequest(Request(path, token), "PATCH", Serialize(body)),
		std::move(done));
}

void Delete(const QString &path, const QString &token, Done done) {
	Finish(Manager().deleteResource(Request(path, token)), std::move(done));
}

} // namespace Svipe::Api
