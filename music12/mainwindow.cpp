#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->progressBar->setStyleSheet(R"(
    /* 整个进度条容器 */
    QSlider::horizontal {
        height: 8px; /* 进度条粗细 */
    }
    /* 底层背景轨道 */
    QSlider::groove:horizontal {
        background: #ccefc8; /* 浅淡浅绿色轨道底色 */
        border-radius: 4px; /* 圆角 */
        height: 8px;
    }
    /* 已播放填充部分 */
    QSlider::sub-page:horizontal {
        background: #63d063; /* 鲜亮浅绿色填充 */
        border-radius: 4px;
        height: 8px;
    }
    /* 拖动滑块圆点 */
    QSlider::handle:horizontal {
        background: #28b928; /* 深一点绿色滑块 */
        width: 14px;
        height: 14px;
        margin: -3px 0; /* 上下居中突出轨道 */
        border-radius: 7px; /* 圆形滑块 */
    }
    /* 滑块按压加深效果 */
    QSlider::handle:horizontal:pressed {
        background: #1e961e;
    }
    )");


//    // ===================== 音量滑块完整初始化代码 =====================
//    // 音量范围0-100，初始音量80
//    ui->volumeSlider->setRange(0, 100);
//    int initVolume = 80;
//    ui->volumeSlider->setValue(initVolume);
//    m_player->setVolume(initVolume);

//    // 左右音量文本初始化
//    ui->volMinLab->setText("0");
//    ui->volMaxLab->setText(QString::number(initVolume));

//    // 浅蓝色音量滑块样式，和播放进度条尺寸完全统一
//    ui->volumeSlider->setStyleSheet(R"(
//    QSlider::horizontal {
//        height: 8px;
//    }
//    QSlider::groove:horizontal {
//        background: #d0e8f8;
//        border-radius: 4px;
//        height: 8px;
//    }
//    QSlider::sub-page:horizontal {
//        background: #73c8f0;
//        border-radius: 4px;
//        height: 8px;
//    }
//    QSlider::handle:horizontal {
//        background: #39a8e0;
//        width: 14px;
//        height: 14px;
//        margin: -3px 0;
//        border-radius: 7px;
//    }
//    QSlider::handle:horizontal:pressed {
//        background: #2888bc;
//    }
//    )");

//    // 绑定滑块信号：拖动 + 点击轨道都能生效
//    connect(ui->volumeSlider, &QSlider::sliderMoved, this, &MainWindow::handleVolumeChanged);
//    connect(ui->volumeSlider, &QSlider::valueChanged, this, &MainWindow::handleVolumeChanged);


    setFixedSize(this->width(),this->height());

    setMainwindow();
    setButton();

    m_player = new QMediaPlayer(this);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    // Qt6: QMediaPlayer自身不再管理音量，必须通过QAudioOutput设置
    m_audioOutput = new QAudioOutput(this);
    m_player->setAudioOutput(m_audioOutput);
#endif
    QString m_musicFile = "C:\\Qt-protect\\0711\\music\\localmusic\\大城小爱-王力宏.mp3";

    m_player->setMedia(QUrl::fromLocalFile(m_musicFile));

    m_player->play();

    connect(ui->playButton,&QPushButton::clicked,this,&MainWindow::handlePlay);

    //播放模式
    connect(ui->modeButton,&QPushButton::clicked,this,&MainWindow::handleMode);
    //下一首
    connect(ui->nextButton,&QPushButton::clicked,this,&MainWindow::handleNext);
    //上一首
    connect(ui->prevButton,&QPushButton::clicked,this,&MainWindow::handlePrev);

    //加载音乐文件夹
    m_musicPath = "C:\\Qt-protect\\0711\\music\\localmusic\\";
    loadMusicPath(m_musicPath);

    //位置变化
    connect(m_player,&QMediaPlayer::positionChanged,this,&MainWindow::handlePostion);
    //时长变化
    connect(m_player,&QMediaPlayer::durationChanged,this,&MainWindow::handleDuration);
    //进度条拖动
    connect(ui->progressBar,&QSlider::sliderMoved,this,&MainWindow::handleSliderMoved);

    // 默认高亮第一首歌并加载歌词
    if(ui->musicList->count() > 0) {
        ui->musicList->setCurrentRow(0);
        QString musicName = ui->musicList->currentItem()->text();
        loadLyric(musicName);
    }

    //双击歌名播放音乐
    connect(ui->musicList,&QListWidget::itemDoubleClicked,this,&MainWindow::playMusic);
    //双击歌词跳转
    connect(ui->musicLyric,&QListWidget::itemDoubleClicked,this,&MainWindow::handleLyricDoubleClicked);

    //===== 网络音乐功能初始化（网易云音乐真实API） =====
    // 网络请求管理器（搜索、歌词、播放URL共用）
    m_netManager = new QNetworkAccessManager(this);

    // 本地下载保存目录
    m_downloadPath = "C:/Qt-protect/0711/music2/downloads/";
    QDir().mkpath(m_downloadPath);

    // 当前播放歌曲初始化
    m_currentSongId = 0;

    // 网络音乐列表初始提示
    ui->musicList_2->addItem("输入关键词搜索网络音乐");

    // 搜索按钮点击 -> 搜索网络音乐
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::handleSearch);
    // 搜索框回车 -> 搜索网络音乐
    connect(ui->lineEdit, &QLineEdit::returnPressed, this, &MainWindow::handleSearch);
    // 双击网络歌曲 -> 流式播放 + 后台下载 + 获取歌词
    connect(ui->musicList_2, &QListWidget::itemDoubleClicked, this, &MainWindow::handleNetworkMusicDoubleClicked);




    // 音量滑块初始化
    ui->volumeSlider->setRange(0, 100);
    int initVolume = 50;
    m_currentVolume = initVolume;
    ui->volumeSlider->setValue(initVolume);
    applyVolume(initVolume);
    ui->volMinLab->setText("0");
    ui->volMaxLab->setText(QString::number(initVolume));

    ui->volumeSlider->setStyleSheet(R"(
    QSlider::horizontal {
        height: 8px;
    }
    QSlider::groove:horizontal {
        background: #d0e8f8;
        border-radius: 4px;
        height: 8px;
    }
    QSlider::sub-page:horizontal {
        background: #73c8f0;
        border-radius: 4px;
        height: 8px;
    }
    QSlider::handle:horizontal {
        background: #39a8e0;
        width: 14px;
        height: 14px;
        margin: -3px 0;
        border-radius: 7px;
    }
    QSlider::handle:horizontal:pressed {
        background: #2888bc;
    }
    )");

    connect(ui->volumeSlider, &QSlider::sliderMoved, this, &MainWindow::handleVolumeChanged);
    connect(ui->volumeSlider, &QSlider::valueChanged, this, &MainWindow::handleVolumeChanged);


}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setMainwindow()
{
    QString filename = ":/images/flower.jpg";
    QPixmap pixmap(filename);

    /* 获取当前窗口的大小 */
    QSize windowSize = this->size();

    /* 将图片缩放到当前窗口的大小 */
    QPixmap scaledPixmap = pixmap.scaled(windowSize,
                                       Qt::KeepAspectRatio,
                                       Qt::SmoothTransformation);
    /* 创建 QPalette 对象并设置背景照片 */
    QPalette palette = this->palette();
    palette.setBrush(QPalette::Background, QBrush(scaledPixmap));

    /* 将调色板应用到窗口上 */
    this->setPalette(palette);
}

void MainWindow::setButton()
{
    QList<QPushButton*> buttons = {
      ui->nextButton,
      ui->playButton,
      ui->prevButton,
      ui->modeButton
    };
    for (QPushButton* btn : buttons) {
      btn->setFixedSize(60, 60);
      btn->setStyleSheet(R"(
              QPushButton {
                  background-color: transparent;
                  border: none;
                  /* 图标正常大小 */
              }
              /* 鼠标按下时的按压效果 */
              QPushButton:pressed {
                  /* 1. 轻微半透白底色，按压高亮 */
                  background-color: rgba(255, 255, 255, 50);
                  /* 2. 图标缩小一点，模拟按下凹陷感 */
                  padding: 6px;
              }
          )");
    }
    ui->prevButton->setIcon(QIcon(":/images/last.png"));
    ui->nextButton->setIcon(QIcon(":/images/next.png"));
    ui->playButton->setIcon(QIcon(":/images/bfpng.png"));
    ui->modeButton->setIcon(QIcon(":/images/shunxu.png"));
//    ui->playButton->setStyleSheet("background-color:transparent");
//    ui->modeButton->setStyleSheet("background-color:transparent");
//    ui->prevButton->setStyleSheet("background-color:transparent");
//    ui->nextButton->setStyleSheet("background-color:transparent");
}

void MainWindow::loadMusicPath(QString filePath)
{
    QDir dir(filePath);
        if(!dir.exists()){
           qDebug()<<"打开文件失败";
           QMessageBox::warning(this,"文件夹","文件夹打开失败");
           return;
        }

        QFileInfoList fileList = dir.entryInfoList(QDir::Files);
        for(auto element:fileList){
           if(element.suffix()=="mp3"){
               ui->musicList->addItem(element.baseName());
           }
        }

        //默认高亮第一首
        ui->musicList->setCurrentRow(0);
}

void MainWindow::playMusic()
{
    QString musicName = ui->musicList->currentItem()->text();
        QString musicAbsPath = m_musicPath + musicName + ".mp3";

        m_player->setMedia(QUrl::fromLocalFile(musicAbsPath));

        // 加载歌词
        loadLyric(musicName);

        // 重新应用当前音量（防止切换歌曲后音量丢失）
        applyVolume(m_currentVolume);

        handlePlay();
        // ========== 新增：标记当前为本地播放 ==========
            m_curPlaySource = Source_Local;

}

void MainWindow::loadLyric(const QString &musicName)
{
    // 清空之前的歌词
        m_lyrics.clear();
        ui->musicLyric->clear();

        // 读取歌词文件
        QString lyricPath = m_musicPath + musicName + ".lrc";
        QFile file(lyricPath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return;
        }

        QTextStream in(&file);
        in.setCodec("UTF-8");
        while (!in.atEnd()) {
            QString line = in.readLine();
            // 解析时间标签 [mm:ss.xx]
            if (line.startsWith("[")) {
                int end1 = line.indexOf("]");
                if (end1 == -1) continue;

                QString timeStr = line.mid(1, end1-1);
                QString text = line.mid(end1 + 1);

                // 解析时间
                QStringList timeParts = timeStr.split(":");
                if (timeParts.size() == 2) {
                    int minutes = timeParts[0].toInt();
                    double seconds = timeParts[1].toDouble();
                    qint64 timestamp = (minutes * 60 + seconds) * 1000;

                    m_lyrics[timestamp] = text;
                }
            }
        }
        file.close();

        // 显示所有歌词
        for (const QString &text : m_lyrics.values()) {
            ui->musicLyric->addItem(text);
        }
}

void MainWindow::updateLyric(qint64 position)
{
    // 安全检查：如果歌词为空，直接返回，避免 lowerBound 越界
        if (m_lyrics.isEmpty()) {
            return;
        }

        // 1. 找到大于等于当前播放位置的第一个位置
        QMap<qint64, QString>::iterator it = m_lyrics.lowerBound(position);

        // 2. 回退一步，找到当前真正应该播放的那句歌词
        if (it != m_lyrics.begin()) {
            --it;
        }

        // 3. 核心优化：不再用 findItems 遍历字符串！
        // 而是通过计算 it 前面有多少个元素，直接得出它在 QListWidget 中的第几行 (Row Index)
        int currentRow = std::distance(m_lyrics.begin(), it);

        // 4. 防抖优化：只有当行数真的发生变化时，才去刷新界面，防止高频重复设置导致卡死
        if (ui->musicLyric->currentRow() != currentRow) {
            ui->musicLyric->setCurrentRow(currentRow);

            // 顺便让歌词列表自动滚动到中间，视觉效果更好
            ui->musicLyric->scrollToItem(ui->musicLyric->currentItem(), QAbstractItemView::PositionAtCenter);
        }
}

void MainWindow::handlePlay()
{
    if (m_player->state()== QMediaPlayer::PlayingState){
            m_player->pause();
            ui->playButton->setIcon(QIcon(":/images/zanying.png"));

        }else{
            m_player->play();
            ui->playButton->setIcon(QIcon(":/images/bfpng.png"));
    }
}

void MainWindow::handleMode()
{
    if(m_mode==ORDER_MODE){
            m_mode  = RANDOM_MODE;
            ui->modeButton->setIcon(QIcon(":/images/suiji.png"));
        }else if(m_mode==RANDOM_MODE){
            m_mode  = CIRCLE_MODE;
            ui->modeButton->setIcon(QIcon(":/images/dq.png"));
        }else if(m_mode==CIRCLE_MODE){
            m_mode  = ORDER_MODE;
            ui->modeButton->setIcon(QIcon(":/images/shunxu.png"));
    }
}

void MainWindow::handleNext()
{
    int curRow = 0;
    int totalCount = 0;
    QListWidget* targetList = nullptr;
    bool isNetSource = false;

    // 根据播放源切换操作列表
    if(m_curPlaySource == Source_Local)
    {
        targetList = ui->musicList;
        totalCount = targetList->count();
        curRow = targetList->currentRow();
        isNetSource = false;
    }
    else if(m_curPlaySource == Source_Network)
    {
        targetList = ui->musicList_2;
        totalCount = m_netMusicList.size();
        // 获取网络列表当前选中item存储的索引
        auto curItem = targetList->currentItem();
        if(curItem)
            curRow = curItem->data(Qt::UserRole).toInt();
        isNetSource = true;
    }

    // 无歌曲直接返回
    if(totalCount <= 0)
        return;

    // ========== 下方选行逻辑完全复制你原有本地代码，一字不改 ==========
    int nextRow=0;
    if(m_mode==ORDER_MODE){
        nextRow = (curRow +1) % totalCount;
    }else if(m_mode==CIRCLE_MODE){
        nextRow =curRow;
    }else if(m_mode==RANDOM_MODE){
        nextRow =curRow;
        int cnt = 0;
        do{
            nextRow = rand()%totalCount;
            cnt++;
        }while((nextRow==curRow) && (cnt<=3));
    }

    // ========== 区分本地/网络执行播放 ==========
    if(!isNetSource)
    {
        // 本地列表：原有逻辑完全不变
        targetList->setCurrentRow(nextRow);
        playMusic();
    }
    else
    {
        // 网络列表：选中对应item，触发双击播放逻辑
        targetList->setCurrentRow(nextRow);
        QListWidgetItem* selectItem = targetList->item(nextRow);
        if(selectItem)
        {
            // 直接调用网络双击播放函数，复用播放+下载+歌词全套逻辑
            handleNetworkMusicDoubleClicked(selectItem);
        }
    }
}

void MainWindow::handlePrev()
{
    int curRow = 0;
    int totalCount = 0;
    QListWidget* targetList = nullptr;
    bool isNetSource = false;

    if(m_curPlaySource == Source_Local)
    {
        targetList = ui->musicList;
        totalCount = targetList->count();
        curRow = targetList->currentRow();
        isNetSource = false;
    }
    else if(m_curPlaySource == Source_Network)
    {
        targetList = ui->musicList_2;
        totalCount = m_netMusicList.size();
        auto curItem = targetList->currentItem();
        if(curItem)
            curRow = curItem->data(Qt::UserRole).toInt();
        isNetSource = true;
    }

    if(totalCount <= 0)
        return;

    // ========== 原有的上一首选行逻辑完全复制，无修改 ==========
    int prevRow=0;
    if(m_mode==ORDER_MODE){
        prevRow = curRow -1;
        if(prevRow<0){
            prevRow = totalCount-1;
        }
    }else if(m_mode==CIRCLE_MODE){
        prevRow =curRow;
    }else if(m_mode==RANDOM_MODE){
        prevRow =curRow;
        int cnt = 0;
        do{
            prevRow = rand()%totalCount;
            cnt++;
        }while((prevRow==curRow) && (cnt<=3));
    }

    // 执行播放
    if(!isNetSource)
    {
        targetList->setCurrentRow(prevRow);
        playMusic();
    }
    else
    {
        targetList->setCurrentRow(prevRow);
        QListWidgetItem* selectItem = targetList->item(prevRow);
        if(selectItem)
        {
            handleNetworkMusicDoubleClicked(selectItem);
        }
    }
}

void MainWindow::handlePostion(int postion)
{
    ui->progressBar->setValue(postion);

        // 更新当前播放时间
        QTime currentTime(0, (postion/60000)%60, (postion/1000)%60);
        ui->currentTime->setText(currentTime.toString("mm:ss"));

        // 更新歌词显示
        updateLyric(postion);
}

void MainWindow::handleDuration(int duration)
{
    ui->progressBar->setRange(0,duration);

        // 更新总时长
        QTime totalTime(0, (duration/60000)%60, (duration/1000)%60);
        ui->totalTime->setText(totalTime.toString("mm:ss"));
}

void MainWindow::handleSliderMoved(int position)
{
    // 设置播放器播放位置
    m_player->setPosition(position);
}

void MainWindow::handleLyricDoubleClicked(QListWidgetItem *item)
{
    // 获取双击的歌词文本
        QString lyricText = item->text();

        // 查找对应的时间戳
        for(auto it = m_lyrics.begin(); it != m_lyrics.end(); ++it) {
            if(it.value() == lyricText) {
                // 设置播放位置
                m_player->setPosition(it.key());
                break;
            }
        }
}

// ==================== 网络音乐功能（网易云音乐真实API） ====================

// 7. 搜索网络音乐：向网易云API发送搜索请求
void MainWindow::searchNetworkMusic()
{
    QString keyword = ui->lineEdit->text().trimmed();
    if (keyword.isEmpty()) {
        return;
    }

    // 清空列表，显示搜索中提示
    ui->musicList_2->clear();
    ui->musicList_2->addItem("正在搜索 \"" + keyword + "\" ...");

    // 构造网易云搜索API URL
    // API: https://music.163.com/api/search/get?s=关键词&type=1&limit=15
    QString encodedKeyword = QString::fromUtf8(
        QUrl::toPercentEncoding(keyword.toUtf8()));
    QString apiUrl = "http://music.163.com/api/search/get?s=" +
                     encodedKeyword + "&type=1&limit=15";

//    QString apiUrl ="https://music.163.com/#/song?id=1383927243";
    // 构造HTTP请求，设置Referer和User-Agent（网易云API需要）
    QNetworkRequest request((QUrl(apiUrl)));
    request.setRawHeader("User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
    request.setRawHeader("Referer", "https://music.163.com");

    // 发送GET请求，异步等待响应
    QNetworkReply *reply = m_netManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        onSearchReply(reply);
    });

    statusBar()->showMessage("正在搜索: " + keyword + " ...", 3000);
}

// 8. 解析搜索结果JSON
void MainWindow::onSearchReply(QNetworkReply *reply)
{
    ui->musicList_2->clear();

    if (reply->error() != QNetworkReply::NoError) {
        ui->musicList_2->addItem("搜索失败: " + reply->errorString());
        reply->deleteLater();
        return;
    }

    // 读取并解析JSON响应
    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isObject()) {
        ui->musicList_2->addItem("解析搜索结果失败");
        reply->deleteLater();
        return;
    }

    QJsonObject rootObj = doc.object();
    QJsonObject resultObj = rootObj["result"].toObject();
    QJsonArray songsArray = resultObj["songs"].toArray();

    if (songsArray.isEmpty()) {
        ui->musicList_2->addItem("未找到相关歌曲");
        reply->deleteLater();
        return;
    }

    // 清空之前的搜索结果
    m_netMusicList.clear();

    // 遍历搜索结果，构建网络音乐列表
    for (const QJsonValue &value : songsArray) {
        QJsonObject songObj = value.toObject();
        NetworkMusic song;
        song.songId = songObj["id"].toVariant().toLongLong();
        song.name = songObj["name"].toString();

        // 歌手可能有多个，用 "/" 连接
        QJsonArray artistsArray = songObj["artists"].toArray();
        QStringList artistNames;
        for (const QJsonValue &artist : artistsArray) {
            artistNames.append(artist.toObject()["name"].toString());
        }
        song.singer = artistNames.join(" / ");

        song.album = songObj["album"].toObject()["name"].toString();

        m_netMusicList.append(song);
    }

    // 显示搜索结果到列表控件
    for (int i = 0; i < m_netMusicList.size(); i++) {
        const NetworkMusic &song = m_netMusicList[i];
        // 显示格式：歌曲名 - 歌手
        QString displayText = song.name + " - " + song.singer;
        QListWidgetItem *item = new QListWidgetItem(displayText);
        // 存储索引，双击时根据索引获取歌曲信息
        item->setData(Qt::UserRole, i);
        ui->musicList_2->addItem(item);
    }

    statusBar()->showMessage("搜索完成，共 " + QString::number(m_netMusicList.size()) + " 首歌曲", 3000);
    reply->deleteLater();
}

// 9. 获取歌曲播放URL并流式播放
//    网易云歌曲URL: https://music.163.com/song/media/outer/url?id=歌曲ID.mp3
//    该URL会302重定向到真实的音频CDN地址，需要先获取重定向地址再交给QMediaPlayer播放
void MainWindow::fetchSongUrlAndPlay(qint64 songId, const QString &songName)
{
    statusBar()->showMessage("正在获取播放地址: " + songName + " ...", 3000);
    // 构造网易云歌曲外链URL
    QString url = QString("http://music.163.com/song/media/outer/url?id=%1.mp3").arg(songId);

    // 发送GET请求（不自动跟随重定向，我们需要拿到重定向地址）
    QNetworkRequest request((QUrl(url)));
    request.setRawHeader("User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
    request.setRawHeader("Referer", "https://music.163.com");

    QNetworkReply *reply = m_netManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        onSongUrlReply(reply);
    });
}

// 10. 处理播放URL的HTTP响应（提取302重定向地址）
void MainWindow::onSongUrlReply(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        // 请求失败，尝试直接用原始URL播放（让QMediaPlayer自己处理重定向）
        statusBar()->showMessage("获取播放地址异常，尝试直接播放...", 3000);
        reply->deleteLater();
        return;
    }

    // 获取重定向目标URL（302跳转后的真实音频地址）
    QVariant redirectVar = reply->attribute(QNetworkRequest::RedirectionTargetAttribute);
    QUrl playUrl;

    if (redirectVar.isValid()) {
        // 有重定向，使用重定向后的URL
        QUrl redirectUrl = redirectVar.toUrl();
        if (redirectUrl.isRelative()) {
            playUrl = reply->url().resolved(redirectUrl);
        } else {
            playUrl = redirectUrl;
        }
    } else {
        // 没有重定向，直接使用原始URL
        playUrl = reply->url();
    }

    reply->deleteLater();

    // 用QMediaPlayer从真实音频CDN地址流式播放
    m_player->setMedia(playUrl);
    m_player->play();
    // 重新应用当前音量（防止切换网络歌曲后音量丢失）
    applyVolume(m_currentVolume);
    ui->playButton->setIcon(QIcon(":/images/bfpng.png"));
    statusBar()->showMessage("正在播放: " + m_currentNetSong);
}

// 11. 获取网络歌词（从网易云API获取）
//    API: https://music.163.com/api/song/lyric?os=pc&id=歌曲ID&lv=-1&kv=-1&tv=-1
void MainWindow::fetchNetworkLyric(qint64 songId)
{
    QString url = QString("http://music.163.com/api/song/lyric?os=pc&id=%1&lv=-1&kv=-1&tv=-1").arg(songId);

    QNetworkRequest request((QUrl(url)));
    request.setRawHeader("User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
    request.setRawHeader("Referer", "https://music.163.com");

    QNetworkReply *reply = m_netManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply, songId]() {
        onLyricReply(reply);
    });
}

// 12. 解析歌词API响应JSON
void MainWindow::onLyricReply(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        qDebug() << "获取歌词失败:" << reply->errorString();
        reply->deleteLater();
        return;
    }

    // 读取并解析JSON
    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isObject()) {
        reply->deleteLater();
        return;
    }

    // 从JSON中提取歌词文本: lrc.lyric 字段
    QJsonObject rootObj = doc.object();
    QJsonObject lrcObj = rootObj["lrc"].toObject();
    QString lrcText = lrcObj["lyric"].toString();

    reply->deleteLater();

    if (lrcText.isEmpty()) {
        qDebug() << "该歌曲暂无歌词";
        return;
    }

    // 直接从LRC文本字符串解析歌词（不需要本地文件）
    parseLyricText(lrcText);
}

// 13. 从LRC文本字符串解析歌词
//    LRC格式: [mm:ss.xx]歌词内容，可能一行有多个时间标签
void MainWindow::parseLyricText(const QString &lrcText)
{
    // 清空之前的歌词
    m_lyrics.clear();
    ui->musicLyric->clear();

    // 按行分割LRC文本
    QStringList lines = lrcText.split("\n");
    // 用于保持歌词显示顺序
    QList<qint64> orderedTimestamps;

    for (const QString &line : lines) {
        QString trimmedLine = line.trimmed();
        if (trimmedLine.isEmpty()) continue;

        // 一行可能有多个时间标签，如 [00:01.00][00:30.00]歌词
        // 循环提取所有时间标签
        int pos = 0;
        QString lyricText;
        QList<qint64> timestampsInLine;

        while (pos < trimmedLine.length()) {
            int start = trimmedLine.indexOf("[", pos);
            if (start == -1) break;
            int end = trimmedLine.indexOf("]", start);
            if (end == -1) break;

            QString timeStr = trimmedLine.mid(start + 1, end - start - 1);
            pos = end + 1;

            // 解析时间 [mm:ss.xx] 或 [mm:ss]
            QStringList timeParts = timeStr.split(":");
            if (timeParts.size() >= 2) {
                bool ok1, ok2;
                int minutes = timeParts[0].toInt(&ok1);
                double seconds = timeParts[1].toDouble(&ok2);
                if (ok1 && ok2) {
                    qint64 timestamp = (qint64)((minutes * 60 + seconds) * 1000);
                    timestampsInLine.append(timestamp);
                }
            }
        }

        // 时间标签后面的文本就是歌词内容
        lyricText = trimmedLine.mid(pos).trimmed();

        // 如果没有歌词文本（纯音乐标记等），跳过
        if (lyricText.isEmpty() && timestampsInLine.isEmpty()) continue;

        // 将每个时间标签和歌词存入map
        for (qint64 ts : timestampsInLine) {
            m_lyrics[ts] = lyricText;
            orderedTimestamps.append(ts);
        }
    }

    // 按时间顺序显示歌词
    std::sort(orderedTimestamps.begin(), orderedTimestamps.end());
    for (qint64 ts : orderedTimestamps) {
        if (m_lyrics.contains(ts)) {
            ui->musicLyric->addItem(m_lyrics[ts]);
        }
    }
}

// ==================== 网络音乐槽函数 ====================

// 搜索按钮点击
void MainWindow::handleSearch()
{
    searchNetworkMusic();
}

// 双击网络歌曲：流式播放 + 后台下载 + 获取歌词
void MainWindow::handleNetworkMusicDoubleClicked(QListWidgetItem *item)
{
    // 获取存储在item中的索引
    int row = item->data(Qt::UserRole).toInt();

    // 防止点击提示项（"正在搜索..."、"未找到"等）
    if (row < 0 || row >= m_netMusicList.size()) {
        return;
    }

    // 获取歌曲信息
    NetworkMusic song = m_netMusicList[row];

    // 记录当前播放的歌曲
    m_currentSongId = song.songId;
    m_currentNetSong = song.name;

    // ★ 1. 获取播放URL并流式播放（从网易云API获取重定向地址后播放）
    fetchSongUrlAndPlay(song.songId, song.name);

    // ★ 2. 从网易云API获取歌词（直接从API返回的JSON解析，不依赖本地文件）
    fetchNetworkLyric(song.songId);

    // ★ 3. 后台多线程下载音乐文件到本地（保存到downloads目录）
    QString musicDownloadUrl = QString("http://music.163.com/song/media/outer/url?id=%1.mp3").arg(song.songId);
    QString musicSavePath = m_downloadPath + song.name + "-" + song.singer + ".mp3";

    if (!QFile::exists(musicSavePath)) {
        DownloadThread *musicThread = new DownloadThread(
            musicDownloadUrl, musicSavePath, song.name,
            DownloadThread::MUSIC_FILE, this);

        connect(musicThread, &DownloadThread::downloadFinished,
                this, &MainWindow::handleDownloadFinished);
        connect(musicThread, &DownloadThread::downloadError,
                this, &MainWindow::handleDownloadError);
        connect(musicThread, &QThread::finished, musicThread, &QObject::deleteLater);

        musicThread->start();
        statusBar()->showMessage("正在播放并后台下载: " + song.name + " - " + song.singer);
    } else {
        statusBar()->showMessage("正在播放: " + song.name + " - " + song.singer + " (已缓存)");
    }

    // ========== 新增：标记当前为网络列表播放 ==========
    m_curPlaySource = Source_Network;

}

// 下载完成处理
void MainWindow::handleDownloadFinished(const QString &songName, const QString &filePath, int fileType)
{
    if (fileType == DownloadThread::MUSIC_FILE) {
        statusBar()->showMessage("音乐下载完成(已缓存到本地): " + songName, 3000);
    } else if (fileType == DownloadThread::LYRIC_FILE) {
        statusBar()->showMessage("歌词下载完成: " + songName, 3000);
    }
}

// 下载失败处理
void MainWindow::handleDownloadError(const QString &songName, const QString &errorMsg)
{
    statusBar()->showMessage("下载失败: " + songName + " - " + errorMsg, 5000);
    qDebug() << "下载失败:" << songName << errorMsg;
}

// ========== 新增音量调节槽函数 ==========
// 音量调节槽函数
void MainWindow::handleVolumeChanged(int vol)
{
    m_currentVolume = vol;
    applyVolume(vol);
    ui->volMaxLab->setText(QString::number(vol));
}

// ========== 统一音量设置函数（自动适配Qt5/Qt6） ==========
void MainWindow::applyVolume(int vol)
{
    if (!m_player)
        return;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    // Qt6: 通过QAudioOutput设置音量，范围0.0~1.0
    if (m_audioOutput)
        m_audioOutput->setVolume(vol / 100.0f);
#else
    // Qt5: 直接通过QMediaPlayer设置音量，范围0~100
    m_player->setVolume(vol);
#endif
}
