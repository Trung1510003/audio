#include "StreamUploader.h"
#include <QNetworkRequest>
#include <QDebug>

StreamUploader::StreamUploader(QObject *parent)
    : QObject(parent), networkManager(new QNetworkAccessManager(this)), isUploading(false)
{}

void StreamUploader::startUploading() {
    isUploading = true;
}

void StreamUploader::stopUploading() {
    isUploading = false;
}

void StreamUploader::uploadAudioData(const QByteArray &data) {
    if (!isUploading || data.isEmpty())
        return;

    QNetworkRequest request(QUrl("http://yourserver.com/upload"));  // Replace with your server
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/octet-stream");

    QNetworkReply *reply = networkManager->post(request, data);
    connect(reply, &QNetworkReply::finished, reply, &QNetworkReply::deleteLater);
}

