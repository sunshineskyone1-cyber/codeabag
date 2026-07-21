#ifndef DOWNLOADTHREAD_H
#define DOWNLOADTHREAD_H

#include <QThread>
#include <QString>
#include <QFile>
#include <QDir>
#include <QFileInfo>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QEventLoop>
#include <QUrl>

/*
 * 多线程HTTP下载类
 * 继承QThread，在独立线程中通过QNetworkAccessManager从HTTP服务器下载文件
 * 支持同时下载多个文件（音乐和歌词），不阻塞UI线程
 */
class DownloadThread : public QThread
{
    Q_OBJECT
public:
    // 文件类型枚举：音乐文件 / 歌词文件
    enum FileType {
        MUSIC_FILE = 0,
        LYRIC_FILE = 1
    };

    /*
     * 构造函数
     * @param url      HTTP下载地址（如 http://localhost:8080/xxx.mp3）
     * @param savePath 本地保存路径
     * @param songName 歌曲名称（用于标识是哪首歌的下载）
     * @param type     文件类型（音乐/歌词）
     * @param parent   父对象
     */
    DownloadThread(const QString &url, const QString &savePath,
                   const QString &songName, FileType type, QObject *parent = nullptr);

    // 重写run方法，在子线程中执行HTTP下载逻辑
    void run() override;

signals:
    // 下载完成信号
    void downloadFinished(const QString &songName, const QString &filePath, int fileType);
    // 下载失败信号
    void downloadError(const QString &songName, const QString &errorMsg);

private:
    QString m_url;       // HTTP下载地址
    QString m_savePath;  // 本地保存路径
    QString m_songName;  // 歌曲名称
    FileType m_type;     // 文件类型
};

#endif // DOWNLOADTHREAD_H
