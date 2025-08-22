#include "MainWindow.h"
#include <QVBoxLayout>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    isRecording(false),
    recorder(new AudioRecorder(this)),
    uploader(new StreamUploader(this))
{
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);

    recordButton = new QPushButton("Start Recording", this);
    layout->addWidget(recordButton);
    connect(recordButton, &QPushButton::clicked, this, &MainWindow::onRecordButtonClicked);

    setCentralWidget(centralWidget);

    // Connect recorder output to uploader input
    connect(recorder, &AudioRecorder::audioDataReady, uploader, &StreamUploader::uploadAudioData);
}

MainWindow::~MainWindow() {
    delete recorder;
    delete uploader;
}

void MainWindow::onRecordButtonClicked() {
    if (!isRecording) {
        recorder->startRecording();
        uploader->startUploading();
        recordButton->setText("Stop Recording");
        isRecording = true;
    } else {
        recorder->stopRecording();
        uploader->stopUploading();
        recordButton->setText("Start Recording");
        isRecording = false;
    }
}
