#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include "AudioRecorder.h"
#include "StreamUploader.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onRecordButtonClicked();

private:
    QPushButton *recordButton;
    bool isRecording;

    AudioRecorder *recorder;
    StreamUploader *uploader;
};

#endif // MAINWINDOW_H
