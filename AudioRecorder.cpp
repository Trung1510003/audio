#include "AudioRecorder.h"
#include <QAudioFormat>
#include <QDebug>

AudioRecorder::AudioRecorder(QObject *parent)
    : QObject(parent), audioInput(nullptr), inputDevice(nullptr)
{}

AudioRecorder::~AudioRecorder() {
    stopRecording();
}

void AudioRecorder::startRecording() {
    QAudioFormat format;
    format.setSampleRate(44100);
    format.setChannelCount(1);
    format.setSampleSize(16);
    format.setCodec("audio/pcm");
    format.setByteOrder(QAudioFormat::LittleEndian);
    format.setSampleType(QAudioFormat::SignedInt);

    QAudioDeviceInfo info = QAudioDeviceInfo::defaultInputDevice();
    if (!info.isFormatSupported(format)) {
        qWarning() << "Format not supported, using nearest";
        format = info.nearestFormat(format);
    }

    audioInput = new QAudioInput(info, format, this);
    inputDevice = audioInput->start();

    connect(inputDevice, &QIODevice::readyRead, this, &AudioRecorder::handleAudioInput);
}

void AudioRecorder::stopRecording() {
    if (audioInput) {
        audioInput->stop();
        audioInput->deleteLater();
        audioInput = nullptr;
    }
}

void AudioRecorder::handleAudioInput() {
    if (!inputDevice)
        return;

    QByteArray data = inputDevice->readAll();
    emit audioDataReady(data);
}

