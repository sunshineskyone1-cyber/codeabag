#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidgetItem>
#include <QMediaPlayer>
#include <QtGlobal>
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QAudioOutput>
#endif
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMessageBox>
#include <QTime>
#include <QTextCodec>
#include <QListWidgetItem>
#include <QRandomGenerator>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QVector>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QPalette>
#include "downloadthread.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// 网络音乐信息结构体（来自网易云音乐API）
struct NetworkMusic {
    qint64 songId;    // 网易云歌曲ID
    QString name;     // 歌曲名
    QString singer;   // 歌手
    QString album;    // 专辑名
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    //1 设置窗体和背景
    void setMainwindow();
    //2 设置按钮
    void setButton();
    //3 加载本地文件夹
    void loadMusicPath(QString filePath);
    //4 播放音乐
    void playMusic();
    //5 加载歌词
    void loadLyric(const QString &musicName);
    //6 更新歌词
    void updateLyric(qint64 position);

    //===== 网络音乐功能（网易云音乐真实API） =====
    //7 搜索网络音乐：向网易云API发送搜索请求
    void searchNetworkMusic();
    //8 解析搜索结果JSON
    void onSearchReply(QNetworkReply *reply);
    //9 获取歌曲播放URL并流式播放
    void fetchSongUrlAndPlay(qint64 songId, const QString &songName);
    //10 处理播放URL的HTTP响应（提取302重定向地址）
    void onSongUrlReply(QNetworkReply *reply);
    //11 获取网络歌词（从网易云API获取）
    void fetchNetworkLyric(qint64 songId);
    //12 解析歌词API响应JSON
    void onLyricReply(QNetworkReply *reply);
    //13 从LRC文本字符串解析歌词（不依赖本地文件）
    void parseLyricText(const QString &lrcText);
    //14 统一音量设置（自动适配Qt5/Qt6 API差异）
    void applyVolume(int vol);

public slots:
    //1 播放暂停
    void handlePlay();
    //2 模式切换
    void handleMode();
    //3 下一首
    void handleNext();
    //4 上一首
    void handlePrev();
    //5 滑块位置
    void handlePostion(int postion);
    //6 时长显示
    void handleDuration(int duration);
    //7 滑块移动
    void handleSliderMoved(int position);
    //8 双击歌词跳转
    void handleLyricDoubleClicked(QListWidgetItem* item);

    //===== 网络音乐槽函数 =====
    //9 搜索按钮点击
    void handleSearch();
    //10 网络歌曲双击：流式播放 + 后台下载 + 获取歌词
    void handleNetworkMusicDoubleClicked(QListWidgetItem* item);
    //11 下载完成
    void handleDownloadFinished(const QString &songName, const QString &filePath, int fileType);
    //12 下载失败
    void handleDownloadError(const QString &songName, const QString &errorMsg);
    // 新增音量调节槽
    void handleVolumeChanged(int vol);


private:
    Ui::MainWindow *ui;
    QMediaPlayer*m_player;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QAudioOutput *m_audioOutput = nullptr;
#endif
    int m_currentVolume = 50;  // 当前音量值（0-100），默认50
    enum PLAYMODE{
        ORDER_MODE ,
        RANDOM_MODE ,
        CIRCLE_MODE
    };

    enum PlaySource {
        Source_Local,    // 本地musicList
        Source_Network   // 网络musicList_2
    };

    PLAYMODE m_mode = ORDER_MODE; //初始化
    QString m_musicPath ;
    QMap<qint64, QString> m_lyrics;

    PlaySource m_curPlaySource = Source_Local; // 默认本地播放


    //===== 网络音乐相关成员 =====
    QNetworkAccessManager *m_netManager;    // 网络请求管理器（搜索、歌词、播放URL）
    QString m_downloadPath;                  // 本地下载保存目录
    QVector<NetworkMusic> m_netMusicList;    // 搜索结果列表
    qint64 m_currentSongId;                  // 当前播放的网络歌曲ID
    QString m_currentNetSong;                // 当前播放的网络歌曲名
};

#endif // MAINWINDOW_H
