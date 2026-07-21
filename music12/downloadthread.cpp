#include "downloadthread.h"

DownloadThread::DownloadThread(const QString &url, const QString &savePath,
                               const QString &songName, FileType type, QObject *parent)
    : QThread(parent)
    , m_url(url)
    , m_savePath(savePath)
    , m_songName(songName)
    , m_type(type)
{
}

void DownloadThread::run()
{
    // 1. 确保目标目录存在
    QDir saveDir = QFileInfo(m_savePath).absoluteDir();
    if (!saveDir.exists()) {
        saveDir.mkpath(".");
    }

    // 2. 如果目标文件已存在则先删除（支持重新下载）
    if (QFile::exists(m_savePath)) {
        QFile::remove(m_savePath);
    }

    // 3. 创建网络管理器，发送HTTP GET请求
    QNetworkAccessManager manager;
    QNetworkRequest request((QUrl(m_url)));
    // 设置User-Agent和Referer，模拟浏览器请求（网易云防盗链需要）
    request.setRawHeader("User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
    request.setRawHeader("Referer", "https://music.163.com");
    // 允许跟随重定向（网易云歌曲URL会302重定向到CDN）
    request.setAttribute(QNetworkRequest::FollowRedirectsAttribute, true);

    QNetworkReply *reply = manager.get(request);

    // 4. 使用QEventLoop在子线程中同步等待下载完成
    //    这样QThread的run()方法会阻塞在这里直到下载结束，但不影响主线程UI
    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    // 5. 检查下载结果
    if (reply->error() == QNetworkReply::NoError) {
        // 下载成功，读取全部数据
        QByteArray data = reply->readAll();

        // 写入本地文件
        QFile file(m_savePath);
        if (file.open(QIODevice::WriteOnly)) {
            file.write(data);
            file.close();
            emit downloadFinished(m_songName, m_savePath, static_cast<int>(m_type));
        } else {
            emit downloadError(m_songName, "无法保存文件到本地: " + m_savePath);
        }
    } else {
        // 下载失败
        emit downloadError(m_songName, "HTTP下载失败: " + reply->errorString());
    }

    // 6. 清理资源
    reply->deleteLater();
}
