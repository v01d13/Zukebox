#pragma once
#include <QMainWindow>
#include "lib/audio/audio_player.h"
#include <QSettings>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void on_pushButton_PlayPause_clicked();
    void on_pushButton_Stop_clicked();
    void on_pushButton_Mute_clicked();
    void on_actionOpen_File_triggered();
    void updatePlayPauseIcon(QMediaPlayer::PlaybackState state);
    void updateSongDuration();
    void updateMuteIcon(bool muted);
    void on_actionOpen_Folder_triggered();
    void on_pushButton_Previous_clicked();
    void on_pushButton_Next_clicked();
    void on_actionExit_triggered();
    void on_verticalSlider_Volume_valueChanged(int value);
    void on_horizontalSlider_DurationChanged(qint64 duration);
    void on_horizontalSlider_PositionChanged(qint64 position);
    void on_horizontalSlider_Released();
private:
    Ui::MainWindow *ui;
    AudioPlayer *m_audioPlayer;
    QString last_Dir;
    QSettings *settings;
};
