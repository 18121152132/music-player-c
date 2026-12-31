# C 版本简易音乐播放器（music-play）

依据《C版本-音乐播放器实现步骤》文档，使用 C 语言与链表、队列、栈三种数据结构实现的菜单驱动音乐播放器。

## 目录结构

```
.
├── music-play/
│   └── music_player.c   # 完整实现（按文档七个阶段 + 主程序整合编写）
├── tests/
│   └── smoke_input.txt  # 冒烟测试输入（覆盖增删改查、排序、队列、播放、历史）
└── README.md
```

## 数据结构

| 结构 | 用途 | 特性 |
| --- | --- | --- |
| `ListNode` 链表 | 歌曲列表管理 | 动态增删、查找、修改、冒泡排序 |
| `Queue` 队列 | 播放队列 | FIFO，出队即播放，支持 Fisher-Yates 洗牌 |
| `Stack` 栈 | 播放历史 | LIFO，最近播放的歌曲在最前面 |

歌曲信息结构体 `Song` 使用 `MAX_NAME_LEN` / `MAX_ARTIST_LEN` / `MAX_ALBUM_LEN` 宏统一定义长度（均为 100），避免文档示例中宏长度（100）与结构体长度（50）不一致导致的输入截断/溢出风险。

## 功能菜单

- 主菜单：歌曲管理 / 播放队列管理 / 播放历史查看 / 播放歌曲（从队列）/ 随机播放 / 退出
- 歌曲管理：添加、删除、修改（回车保持原值）、查询、显示全部、按名称排序
- 播放队列管理：按歌名入队、显示队列、清空队列、随机打乱队列
- 播放与历史：播放时从队头出队并压入历史栈；随机播放从歌曲列表随机选歌并记入历史

## 编译与运行

### GCC / Dev-C++（Windows 控制台中文显示）

```bash
cd music-play
gcc music_player.c -o music_player.exe -fexec-charset=GBK
./music_player.exe
```

> 在 UTF-8 终端（如 Git Bash / VS Code 终端）下可直接 `gcc music_player.c -o music_player` 编译，无需 `-fexec-charset=GBK`。

### MSVC（Visual Studio 开发者命令提示符）

```bat
cl /utf-8 /W3 music_player.c
music_player.exe
```

### 冒烟测试

```bash
./music-play/music_player.exe < tests/smoke_input.txt
```

输入支持 EOF 安全退出；非法菜单输入会提示重新输入，不会造成死循环。退出时释放链表、队列与栈的全部动态内存。

## Git 提交

```bash
git add .
git commit -m "music play"
git push origin master
```
