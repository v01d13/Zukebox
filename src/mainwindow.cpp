#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "lib/utils/icon_utils.h"
#include "lib/utils/file_utils.h"
#include <QFileDialog>
#include <QTime>
#include <QStyle>
#include <QSettings>
#include <QDir>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->centralwidget->setStyleSheet(
        "QWidget {"
        "background: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0, "
        "stop:0 #1e3a8a, stop:1 #312e81);"
        "}"
        );

    // Initialize AudioPlayer
    m_audioPlayer = new AudioPlayer(this);

    // Set initial volume
    m_audioPlayer->setVolume(ui->verticalSlider_Volume->value());

    // Connect signals
    connect(m_audioPlayer->player(), &QMediaPlayer::playbackStateChanged,
            this, &MainWindow::updatePlayPauseIcon);

    connect(m_audioPlayer->player(), &QMediaPlayer::positionChanged,
            this, &MainWindow::updateSongDuration);

    connect(m_audioPlayer->player(), &QMediaPlayer::durationChanged,
            this, &MainWindow::updateSongDuration);

    // When song loads
    connect(m_audioPlayer->player(), &QMediaPlayer::durationChanged,
            this, [=](qint64 duration){
                ui->horizontalSlider_Duration->setMaximum(duration); // duration in ms
                ui->horizontalSlider_Duration->setMinimum(0);
            });

    // Update slider as song plays
    connect(m_audioPlayer->player(), &QMediaPlayer::positionChanged,
            this, [=](qint64 position){
                if(!ui->horizontalSlider_Duration->isSliderDown())
                    ui->horizontalSlider_Duration->setValue(position);
            });

    // Seek when user drags slider
    connect(ui->horizontalSlider_Duration, &QSlider::sliderReleased, this, [=](){
        int value = ui->horizontalSlider_Duration->value();
        m_audioPlayer->player()->setPosition(value);
            });

    // Play next song when song ends
    connect(m_audioPlayer->player(), &QMediaPlayer::mediaStatusChanged,
            this, [=](QMediaPlayer::MediaStatus status){
                if (status == QMediaPlayer::EndOfMedia) {
                    m_audioPlayer->nextTrack();
                    QFileInfo file(m_audioPlayer->player()->source().toLocalFile());
                    ui->lbl_NowPlaying->setText(QString("Now Playing: %1").arg(file.completeBaseName()));
                }
            });

    // Set initial button icons
    ui->pushButton_PlayPause->setIcon(
        recolorIcon(style()->standardIcon(QStyle::SP_MediaPlay), ui->pushButton_PlayPause->size(), Qt::white)
        );
    ui->pushButton_Stop->setIcon(
        recolorIcon(style()->standardIcon(QStyle::SP_MediaStop), ui->pushButton_Stop->size(), Qt::white)
        );
    ui->pushButton_Previous->setIcon(
        recolorIcon(style()->standardIcon(QStyle::SP_MediaSkipBackward), ui->pushButton_Previous->size(), Qt::white)
        );
    ui->pushButton_Next->setIcon(
        recolorIcon(style()->standardIcon(QStyle::SP_MediaSkipForward), ui->pushButton_Next->size(), Qt::white)
        );
    ui->pushButton_Mute->setIcon(
        recolorIcon(style()->standardIcon(QStyle::SP_MediaVolume), ui->pushButton_Mute->size(), Qt::white)
        );

    QSettings settings("Something", "Zukebox", this);  // Change to your org/app name
    last_Dir = settings.value("lastDir", QDir::homePath()).toString();
}

MainWindow::~MainWindow()
{
    QSettings settings("Something", "Zukebox");
    settings.setValue("lastDir", last_Dir);

    delete ui;
}

void MainWindow::on_pushButton_PlayPause_clicked()
{
    // Toggle play/pause
    m_audioPlayer->playPause();
}

void MainWindow::on_pushButton_Stop_clicked()
{
    m_audioPlayer->stop();
}

void MainWindow::on_pushButton_Mute_clicked()
{
    m_audioPlayer->toggleMute();
    updateMuteIcon(m_audioPlayer->isMuted());
}

void MainWindow::on_actionOpen_File_triggered()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("Select Audio File"),
        last_Dir
        );
    if(fileName.isEmpty()) return;

    last_Dir = QFileInfo(fileName).absolutePath();

    m_audioPlayer->setSource(QUrl::fromLocalFile(fileName));
    QFileInfo file(fileName);
    ui->lbl_NowPlaying->setText(QString("Now Playing: %1").arg(file.completeBaseName()));
    m_audioPlayer->play();
}

void MainWindow::updatePlayPauseIcon(QMediaPlayer::PlaybackState state)
{
    QSize iconSize = ui->pushButton_PlayPause->size() * 0.3;
    QColor whiteColor = Qt::white;

    if (state == QMediaPlayer::PlayingState)
        ui->pushButton_PlayPause->setIcon(
            recolorIcon(style()->standardIcon(QStyle::SP_MediaPause), iconSize, whiteColor));
    else
        ui->pushButton_PlayPause->setIcon(
            recolorIcon(style()->standardIcon(QStyle::SP_MediaPlay), iconSize, whiteColor));
}

void MainWindow::updateMuteIcon(bool muted)
{
    QSize iconSize = ui->pushButton_Mute->size() * 0.4;
    QColor whiteColor = Qt::white;

    if (muted)
        ui->pushButton_Mute->setIcon(
            recolorIcon(style()->standardIcon(QStyle::SP_MediaVolumeMuted), iconSize, whiteColor));
    else
        ui->pushButton_Mute->setIcon(
            recolorIcon(style()->standardIcon(QStyle::SP_MediaVolume), iconSize, whiteColor));
}

void MainWindow::updateSongDuration()
{
    qint64 pos = m_audioPlayer->player()->position();
    qint64 dur = m_audioPlayer->player()->duration();

    QTime currentTime((pos/3600000)%60, (pos/60000)%60, (pos/1000)%60);
    QTime totalTime((dur/3600000)%60, (dur/60000)%60, (dur/1000)%60);

    ui->lbl_time->setText(currentTime.toString("mm:ss") + " | " + totalTime.toString("mm:ss"));
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    auto scaleIcon = [](QPushButton *btn){
        QSize size = btn->size();
        btn->setIcon(recolorIcon(btn->icon(), size, Qt::white));
        btn->setIconSize(size * 0.4);
    };

    scaleIcon(ui->pushButton_PlayPause);
    scaleIcon(ui->pushButton_Stop);
    scaleIcon(ui->pushButton_Next);
    scaleIcon(ui->pushButton_Previous);
    scaleIcon(ui->pushButton_Mute);
}

void MainWindow::on_actionOpen_Folder_triggered()
{
    QString folderPath = QFileDialog::getExistingDirectory(
        this,
        tr("Select Folder"),
        last_Dir
        );
    if(folderPath.isEmpty()) return;

    last_Dir = folderPath;

    std::vector<QString> mp3Files = getFilesWithExtensions(folderPath, std::vector<QString>{".mp3", ".flac", ".aac"});
    if(mp3Files.empty()) return;

    m_audioPlayer->setPlaylist(mp3Files);

    // Show first track name
    QFileInfo file(mp3Files[0]);
    ui->lbl_NowPlaying->setText(QString("Now Playing: %1").arg(file.completeBaseName()));
}


void MainWindow::on_pushButton_Previous_clicked()
{
    m_audioPlayer->previousTrack();
    QFileInfo file(m_audioPlayer->player()->source().toLocalFile());
    ui->lbl_NowPlaying->setText(QString("Now Playing: %1").arg(file.completeBaseName()));
}


void MainWindow::on_pushButton_Next_clicked()
{
    m_audioPlayer->nextTrack();
    QFileInfo file(m_audioPlayer->player()->source().toLocalFile());
    ui->lbl_NowPlaying->setText(QString("Now Playing: %1").arg(file.completeBaseName()));
}


void MainWindow::on_actionExit_triggered()
{
    QApplication::quit();
}


void MainWindow::on_verticalSlider_Volume_valueChanged(int value)
{
    m_audioPlayer->setVolume(value);
}

// Update slider as song plays
void MainWindow::on_horizontalSlider_PositionChanged(qint64 position) {
    if(!ui->horizontalSlider_Duration->isSliderDown())
        ui->horizontalSlider_Duration->setValue(position);

    // Update time label
    qint64 dur = m_audioPlayer->player()->duration();
    QTime currentTime((position/3600000)%60, (position/60000)%60, (position/1000)%60);
    QTime totalTime((dur/3600000)%60, (dur/60000)%60, (dur/1000)%60);
    ui->lbl_time->setText(currentTime.toString("mm:ss") + " | " + totalTime.toString("mm:ss"));
}

// Update slider maximum when song duration changes
void MainWindow::on_horizontalSlider_DurationChanged(qint64 duration) {
    ui->horizontalSlider_Duration->setMaximum(duration);
}

// User releases slider → seek song
void MainWindow::on_horizontalSlider_Released() {
    int value = ui->horizontalSlider_Duration->value();
    m_audioPlayer->player()->setPosition(value);
}
