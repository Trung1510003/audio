#ifndef STREAMUPLOADER_H
#define STREAMUPLOADER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QBuffer>

class StreamUploader : public QObject {
    Q_OBJECT

public:
    explicit StreamUploader(QObject *parent = nullptr);
    void startUploading();
    void stopUploading();

public slots:
    void uploadAudioData(const QByteArray &data);

private:
    QNetworkAccessManager *networkManager;
    bool isUploading;
};

#endif // STREAMUPLOADER_H

