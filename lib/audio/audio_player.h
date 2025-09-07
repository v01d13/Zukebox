#pragma once
#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QUrl>
#include <vector>
#include <QString>

class AudioPlayer : public QObject {
    Q_OBJECT
public:
    explicit AudioPlayer(QObject *parent = nullptr);

    void setVolume(int value);
    void toggleMute();
    void playPause();
    void stop();
    void play();
    void setSource(const QUrl &url);

    void setPlaylist(const std::vector<QString>& files);
    void nextTrack();
    void previousTrack();
    QMediaPlayer::MediaStatus status_() const;

    QMediaPlayer* player() const { return m_player; }
    QAudioOutput* audioOutput() const { return m_audioOutput; }
    bool isMuted() const { return m_isMuted; }

private:
    QMediaPlayer *m_player;
    QAudioOutput *m_audioOutput;
    bool m_isMuted = false;

    std::vector<QString> m_playlist;
    int m_currentIndex = -1;

    void playCurrent();
};
