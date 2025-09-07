#include "audio_player.h"
#include <QMediaDevices>
#include <QAudioDevice>
#include <QTimer>

AudioPlayer::AudioPlayer(QObject *parent) : QObject(parent) {
    m_audioOutput = new QAudioOutput(QMediaDevices::defaultAudioOutput(), this);
    m_player = new QMediaPlayer(this);
    m_player->setAudioOutput(m_audioOutput);
}

void AudioPlayer::setVolume(int value) {
    if (m_audioOutput) m_audioOutput->setVolume(value / 100.0);
}

void AudioPlayer::toggleMute() {
    if (!m_audioOutput) return;
    m_isMuted = !m_isMuted;
    m_audioOutput->setMuted(m_isMuted);
}

void AudioPlayer::playPause() {
    if (!m_player) return;
    if (m_player->playbackState() == QMediaPlayer::PlayingState)
        m_player->pause();
    else
        m_player->play();
}

void AudioPlayer::stop() {
    if (m_player) m_player->stop();
}

void AudioPlayer::setSource(const QUrl &url) {
    if (!m_player) return;
    m_player->setSource(url);
    play();
}

void AudioPlayer::play() {
    if (m_player) m_player->play();
}

void AudioPlayer::setPlaylist(const std::vector<QString>& files) {
    m_playlist = files;
    m_currentIndex = 0;
    if (!m_playlist.empty()) playCurrent();
}

void AudioPlayer::playCurrent() {
    if (m_currentIndex >= 0 && m_currentIndex < (int)m_playlist.size()) {
        m_player->setSource(QUrl::fromLocalFile(m_playlist[m_currentIndex]));
        play();
    }
}

void AudioPlayer::nextTrack() {
    if (m_playlist.empty()) return;
    m_currentIndex = (m_currentIndex + 1) % m_playlist.size();
    playCurrent();
}

void AudioPlayer::previousTrack() {
    if (m_playlist.empty()) return;
    m_currentIndex = (m_currentIndex - 1 + m_playlist.size()) % m_playlist.size();
    playCurrent();
}

QMediaPlayer::MediaStatus AudioPlayer::status_() const {
    return m_player->mediaStatus();
}
