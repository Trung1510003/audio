AudioRecorder.h
#ifndef AUDIORECORDER_H
#define AUDIORECORDER_H

#include <QObject>
#include <QAudioInput>
#include <QBuffer>

class AudioRecorder : public QObject {
    Q_OBJECT

public:
    explicit AudioRecorder(QObject *parent = nullptr);
    ~AudioRecorder();

    void startRecording();
    void stopRecording();

signals:
    void audioDataReady(const QByteArray &data);

private slots:
    void handleAudioInput();

private:
    QAudioInput *audioInput;
    QIODevice *inputDevice;
};

#endif // AUDIORECORDER_H

