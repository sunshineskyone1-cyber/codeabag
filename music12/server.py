#!/usr/bin/env python3
"""
本地HTTP服务器 - 模拟云端音乐服务器
启动后可通过 http://localhost:8080/ 访问项目目录下的所有文件

使用方法：
    python server.py

然后在Qt音乐播放器中搜索并双击网络歌曲即可从服务器流式播放
"""

import http.server
import socketserver
import os
import sys

# 服务器端口
PORT = 8080


class MusicHTTPRequestHandler(http.server.SimpleHTTPRequestHandler):
    """自定义HTTP请求处理器，添加CORS支持"""

    def __init__(self, *args, **kwargs):
        # 服务目录为脚本所在目录（项目根目录）
        directory = os.path.dirname(os.path.abspath(__file__))
        super().__init__(*args, directory=directory, **kwargs)

    def end_headers(self):
        # 添加CORS头，允许跨域访问
        self.send_header('Access-Control-Allow-Origin', '*')
        self.send_header('Access-Control-Allow-Methods', 'GET, OPTIONS')
        self.send_header('Access-Control-Allow-Headers', '*')
        super().end_headers()

    def log_message(self, format, *args):
        # 简化日志输出
        path = self.path
        if '?' in path:
            path = path.split('?')[0]
        print(f"  [{self.command}] {path}")


def main():
    # 切换到脚本所在目录
    os.chdir(os.path.dirname(os.path.abspath(__file__)))

    # 允许端口复用，避免 "Address already in use" 错误
    socketserver.TCPServer.allow_reuse_address = True

    try:
        with socketserver.TCPServer(("", PORT), MusicHTTPRequestHandler) as httpd:
            print("=" * 50)
            print("  Cloud Music Server")
            print("=" * 50)
            print(f"  Server URL : http://localhost:{PORT}")
            print(f"  Directory  : {os.getcwd()}")
            print(f"  Status     : Running")
            print("=" * 50)
            print("  Available endpoints:")
            print(f"    http://localhost:{PORT}/netmusic/musiclist.json")
            print(f"    http://localhost:{PORT}/localmusic/<song>.mp3")
            print(f"    http://localhost:{PORT}/netmusic/<lyrics>.lrc")
            print("=" * 50)
            print("  Press Ctrl+C to stop the server")
            print()

            httpd.serve_forever()
    except KeyboardInterrupt:
        print("\n\nServer stopped.")
    except OSError as e:
        if e.errno == 48 or "Address already in use" in str(e):
            print(f"ERROR: Port {PORT} is already in use.")
            print("Please close the other program using this port, or change PORT in server.py")
        else:
            print(f"ERROR: {e}")
        sys.exit(1)


if __name__ == "__main__":
    main()
