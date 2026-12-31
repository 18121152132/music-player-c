// ==================== 第一阶段：项目基础搭建 ====================
// 步骤1.1：项目文件 music-play/music_player.c
// 步骤1.2：添加必要的头文件
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS  /* 兼容 MSVC 的 strcpy 警告 */
#endif
#include <stdio.h>   // 用于输入输出（printf, scanf, fgets等）
#include <stdlib.h>  // 用于动态内存分配（malloc, free）
#include <string.h>  // 用于字符串操作（strcpy, strcmp, strlen等）
#include <time.h>    // 用于随机数生成（time, srand, rand）

// 步骤1.3：定义常量
#define MAX_NAME_LEN   100   // 歌曲名称最大长度
#define MAX_ARTIST_LEN 100   // 歌手名称最大长度
#define MAX_ALBUM_LEN  100   // 专辑名称最大长度

// ==================== 第二阶段：数据结构定义 ====================

// 步骤2.1：歌曲信息结构体（大驼峰命名）
typedef struct {
    char name[MAX_NAME_LEN];      // 歌曲名称
    char artist[MAX_ARTIST_LEN];  // 歌手
    char album[MAX_ALBUM_LEN];    // 专辑
} Song;

// 步骤2.2：链表节点（用于存储歌曲列表）
typedef struct ListNode {
    Song song;              // 存储歌曲信息
    struct ListNode* next;  // 指向下一个节点的指针
} ListNode;

// 步骤2.3：队列节点（用于播放队列，FIFO）
typedef struct QueueNode {
    Song song;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode* front;  // 队头指针（出队位置）
    QueueNode* rear;   // 队尾指针（入队位置）
    int size;          // 队列大小
} Queue;

// 步骤2.4：栈节点（用于播放历史，LIFO）
typedef struct StackNode {
    Song song;                 // 播放过的歌曲信息
    struct StackNode* next;    // 指向下一个栈节点
} StackNode;

typedef struct Stack {
    StackNode* top;  // 栈顶指针
    int size;        // 栈大小
} Stack;

// ==================== 辅助输入工具 ====================

// 读取一行文本，成功返回 1，遇到 EOF 返回 0
static int readLine(const char* prompt, char* buffer, size_t size) {
    if (prompt != NULL) {
        printf("%s", prompt);
    }
    if (buffer == NULL || size == 0) {
        return 0;
    }
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    buffer[strcspn(buffer, "\n")] = '\0';  // 移除 fgets 读取的换行符
    return 1;
}

// 读取菜单选项：返回 >=0 的合法选项，-1 表示 EOF，-2 表示输入无效
static int readMenuChoice(const char* prompt) {
    char buffer[32];
    char* end = NULL;
    long value;

    if (!readLine(prompt, buffer, sizeof(buffer))) {
        return -1;
    }
    if (buffer[0] == '\0') {
        return -2;
    }
    value = strtol(buffer, &end, 10);
    while (*end == ' ' || *end == '\t') {
        end++;
    }
    if (*end != '\0' || value < 0 || value > 100000) {
        return -2;
    }
    return (int)value;
}

// ==================== 第三阶段：链表操作实现（歌曲列表管理） ====================

// 步骤3.1：创建链表节点
ListNode* createListNode(Song song) {
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));
    if (node == NULL) {  // 参数/内存分配校验
        printf("内存分配失败！\n");
        return NULL;
    }
    node->song = song;
    node->next = NULL;
    return node;
}

// 步骤3.2：在链表末尾添加歌曲（使用二级指针修改头指针）
void addSongToList(ListNode** head, Song song) {
    ListNode* newNode;
    ListNode* current;

    if (head == NULL) {
        return;
    }
    if (song.name[0] == '\0') {
        printf("歌曲名称不能为空，添加失败！\n");
        return;
    }

    newNode = createListNode(song);  // 创建新节点
    if (newNode == NULL) {
        return;
    }

    if (*head == NULL) {  // 链表为空，新节点成为头节点
        *head = newNode;
    } else {              // 遍历到链表末尾并连接新节点
        current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    printf("歌曲 \"%s\" 添加成功！\n", song.name);
}

// 步骤3.3：根据名称查找歌曲
ListNode* findSongInList(ListNode* head, const char* name) {
    ListNode* current = head;
    if (name == NULL) {
        return NULL;
    }
    while (current != NULL) {
        if (strcmp(current->song.name, name) == 0) {
            return current;  // 找到匹配的歌曲
        }
        current = current->next;
    }
    return NULL;  // 未找到
}

// 步骤3.4：根据名称删除歌曲，返回 0：删除失败；返回 1：删除成功
int deleteSongFromList(ListNode** head, const char* name) {
    ListNode* current;
    ListNode* prev = NULL;

    if (head == NULL || name == NULL || *head == NULL) {
        printf("歌曲列表为空！\n");
        return 0;
    }
    current = *head;

    // 如果删除的是头节点（特殊情况）
    if (strcmp(current->song.name, name) == 0) {
        *head = current->next;
        free(current);
        printf("歌曲 \"%s\" 删除成功！\n", name);
        return 1;
    }

    // 遍历链表查找要删除的节点，prev 记录前一个节点
    while (current != NULL && strcmp(current->song.name, name) != 0) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) {  // 异常判断：走到末尾空指针，说明未找到
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    prev->next = current->next;  // 将前一个节点连接到当前节点的下一个节点
    free(current);               // 释放被删除节点的内存
    printf("歌曲 \"%s\" 删除成功！\n", name);
    return 1;
}

// 步骤3.5：显示所有歌曲
void displayAllSongs(ListNode* head) {
    ListNode* current = head;
    int index = 1;

    if (head == NULL) {
        printf("歌曲列表为空！\n");
        return;
    }

    printf("\n========== 歌曲列表 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("================================\n\n");
}

// 步骤3.6：修改歌曲信息（可选），直接回车保持原值
// 返回 1：修改成功；0：未找到歌曲；-1：输入结束（EOF）
int modifySongInList(ListNode* head, const char* name) {
    ListNode* node = findSongInList(head, name);
    char newName[MAX_NAME_LEN];
    char newArtist[MAX_ARTIST_LEN];
    char newAlbum[MAX_ALBUM_LEN];

    if (node == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name == NULL ? "" : name);
        return 0;
    }

    printf("当前歌曲信息：\n");
    printf("  名称：%s\n", node->song.name);
    printf("  歌手：%s\n", node->song.artist);
    printf("  专辑：%s\n", node->song.album);
    printf("\n请输入新的信息（直接回车保持原值）：\n");

    if (!readLine("新名称：", newName, sizeof(newName))) {
        return -1;
    }
    if (strlen(newName) > 0) {
        strcpy(node->song.name, newName);
    }

    if (!readLine("新歌手：", newArtist, sizeof(newArtist))) {
        return -1;
    }
    if (strlen(newArtist) > 0) {
        strcpy(node->song.artist, newArtist);
    }

    if (!readLine("新专辑：", newAlbum, sizeof(newAlbum))) {
        return -1;
    }
    if (strlen(newAlbum) > 0) {
        strcpy(node->song.album, newAlbum);
    }

    printf("修改成功！\n");
    return 1;
}

// 步骤3.7：按名称排序（冒泡排序，可选；只交换数据不交换节点）
void sortSongsByName(ListNode** head) {
    int swapped;
    ListNode* ptr1;
    ListNode* lptr = NULL;

    if (head == NULL || *head == NULL || (*head)->next == NULL) {
        return;  // 空链表或只有一个节点，无需排序
    }

    do {
        swapped = 0;
        ptr1 = *head;
        while (ptr1->next != lptr) {
            if (strcmp(ptr1->song.name, ptr1->next->song.name) > 0) {
                Song temp = ptr1->song;
                ptr1->song = ptr1->next->song;
                ptr1->next->song = temp;
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("歌曲列表已按名称排序！\n");
}

// ==================== 第四阶段：队列操作实现（播放队列） ====================

// 步骤4.1：初始化队列
void initQueue(Queue* queue) {
    if (queue == NULL) {
        return;
    }
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

// 内部入队实现，silent 为 1 时不打印提示（供洗牌重建队列使用）
static int enqueueSilent(Queue* queue, Song song, int silent) {
    QueueNode* newNode;
    if (queue == NULL) {
        return 0;
    }
    newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return 0;
    }
    newNode->song = song;
    newNode->next = NULL;

    if (queue->rear == NULL) {  // 队列为空，新节点既是队头也是队尾
        queue->front = newNode;
        queue->rear = newNode;
    } else {                    // 连接到队尾并更新 rear
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    queue->size++;
    if (!silent) {
        printf("歌曲 \"%s\" 已添加到播放队列！\n", song.name);
    }
    return 1;
}

// 步骤4.2：入队（添加歌曲到播放队列）
void enqueue(Queue* queue, Song song) {
    (void)enqueueSilent(queue, song, 0);
}

// 步骤4.3：出队（播放下一首），返回 0：队列为空；返回 1：出队成功
int dequeue(Queue* queue, Song* song) {
    QueueNode* temp;
    if (queue == NULL || song == NULL || queue->front == NULL) {
        printf("播放队列为空！\n");
        return 0;
    }

    temp = queue->front;
    *song = temp->song;                  // 将歌曲信息复制到输出参数
    queue->front = queue->front->next;   // front 移动到下一个节点

    if (queue->front == NULL) {          // 队列变空，rear 也要设为 NULL
        queue->rear = NULL;
    }
    free(temp);                          // 释放原队头节点的内存
    queue->size--;
    return 1;
}

// 步骤4.4：显示播放队列
void displayQueue(Queue* queue) {
    QueueNode* current;
    int index = 1;

    if (queue == NULL || queue->front == NULL) {
        printf("播放队列为空！\n");
        return;
    }

    printf("\n========== 播放队列 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");
    current = queue->front;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("================================\n");
    printf("队列中共有 %d 首歌曲\n\n", queue->size);
}

// 步骤4.5：清空队列
void clearQueue(Queue* queue) {
    if (queue == NULL) {
        return;
    }
    while (queue->front != NULL) {
        QueueNode* temp = queue->front;
        queue->front = queue->front->next;
        free(temp);
    }
    queue->rear = NULL;
    queue->size = 0;
}

// ==================== 第五阶段：栈操作实现（播放历史） ====================

// 步骤5.1：初始化栈
void initStack(Stack* stack) {
    if (stack == NULL) {
        return;
    }
    stack->top = NULL;
    stack->size = 0;
}

// 步骤5.2：入栈（记录播放历史）
void push(Stack* stack, Song song) {
    StackNode* newNode;
    if (stack == NULL) {
        return;
    }
    newNode = (StackNode*)malloc(sizeof(StackNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }
    newNode->song = song;
    newNode->next = stack->top;  // 新节点指向原来的栈顶
    stack->top = newNode;        // 新节点成为新的栈顶
    stack->size++;
}

// 步骤5.3：出栈（查看最近播放），返回 0：栈为空；返回 1：出栈成功
int pop(Stack* stack, Song* song) {
    StackNode* temp;
    if (stack == NULL || song == NULL || stack->top == NULL) {
        printf("播放历史为空！\n");
        return 0;
    }

    temp = stack->top;
    *song = temp->song;
    stack->top = stack->top->next;  // 栈顶指向下一个节点
    free(temp);                     // 释放被删除节点的内存
    stack->size--;
    return 1;
}

// 步骤5.4：显示播放历史（不删除元素），最后播放的歌曲在最前面
void displayStack(Stack* stack) {
    StackNode* current;
    int index = 1;

    if (stack == NULL || stack->top == NULL) {
        printf("播放历史为空！\n");
        return;
    }

    printf("\n========== 播放历史 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");
    current = stack->top;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("================================\n");
    printf("历史记录中共有 %d 首歌曲\n\n", stack->size);
}

// 步骤5.5：清空栈
void clearStack(Stack* stack) {
    if (stack == NULL) {
        return;
    }
    while (stack->top != NULL) {
        StackNode* temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }
    stack->size = 0;
}

// ==================== 第六阶段：辅助功能实现 ====================

// 步骤6.1：输入歌曲信息（使用 fgets，比 scanf 更安全）
Song inputSong(void) {
    Song song;
    song.name[0] = '\0';
    song.artist[0] = '\0';
    song.album[0] = '\0';

    if (!readLine("请输入歌曲名称：", song.name, sizeof(song.name))) {
        return song;
    }
    if (!readLine("请输入歌手：", song.artist, sizeof(song.artist))) {
        return song;
    }
    if (!readLine("请输入专辑：", song.album, sizeof(song.album))) {
        return song;
    }
    return song;
}

// 步骤6.2：获取链表长度
int getListLength(ListNode* head) {
    int count = 0;
    ListNode* current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

// 步骤6.3：从歌曲列表中随机选择一首歌曲，返回 NULL 表示列表为空
Song* getRandomSong(ListNode* head) {
    int length = getListLength(head);
    int index;
    ListNode* current = head;

    if (length == 0) {
        return NULL;
    }
    index = rand() % length;  // 使用 rand() % length 生成随机索引
    while (index > 0 && current != NULL) {
        current = current->next;
        index--;
    }
    return current == NULL ? NULL : &current->song;
}

// 随机打乱播放队列（Fisher-Yates 洗牌算法）
void shuffleQueue(Queue* queue) {
    int size;
    int i;
    int j;
    Song* songs;
    QueueNode* current;

    if (queue == NULL || queue->front == NULL || queue->size <= 1) {
        printf("播放队列为空或只有一首歌曲，无需打乱！\n");
        return;
    }

    size = queue->size;
    songs = (Song*)malloc((size_t)size * sizeof(Song));
    if (songs == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    // 将队列中的歌曲复制到数组
    current = queue->front;
    for (i = 0; i < size && current != NULL; i++) {
        songs[i] = current->song;
        current = current->next;
    }

    // Fisher-Yates 洗牌：从后往前，每个位置与前面的随机位置交换
    for (i = size - 1; i > 0; i--) {
        j = rand() % (i + 1);
        Song temp = songs[i];
        songs[i] = songs[j];
        songs[j] = temp;
    }

    clearQueue(queue);  // 清空原队列

    // 将打乱后的歌曲重新入队（静默模式，不打印消息）
    for (i = 0; i < size; i++) {
        if (!enqueueSilent(queue, songs[i], 1)) {
            clearQueue(queue);
            free(songs);
            return;
        }
    }

    free(songs);
    printf("播放队列已随机打乱！\n");
}

// ==================== 第七阶段：菜单系统实现 ====================

// 步骤7.1：主菜单
void showMainMenu(void) {
    printf("\n========== 音乐播放器 ==========\n");
    printf("1. 歌曲管理\n");
    printf("2. 播放队列管理\n");
    printf("3. 播放历史查看\n");
    printf("4. 播放歌曲（从队列中播放）\n");
    printf("5. 随机播放（从歌曲列表中随机选择）\n");
    printf("0. 退出程序\n");
    printf("================================\n");
}

// 步骤7.2：子菜单
void showSongMenu(void) {
    printf("\n========== 歌曲管理 ==========\n");
    printf("1. 添加歌曲\n");
    printf("2. 删除歌曲\n");
    printf("3. 修改歌曲\n");
    printf("4. 查询歌曲\n");
    printf("5. 显示所有歌曲\n");
    printf("6. 按名称排序\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
}

void showQueueMenu(void) {
    printf("\n========== 播放队列管理 ==========\n");
    printf("1. 添加歌曲到播放队列\n");
    printf("2. 显示播放队列\n");
    printf("3. 清空播放队列\n");
    printf("4. 随机打乱播放队列\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
}

// 菜单子流程：返回 1 表示遇到 EOF 需要退出程序，返回 0 表示正常返回主菜单
static int handleSongMenu(ListNode** songList) {
    char name[MAX_NAME_LEN];
    Song song;
    int subChoice;

    for (;;) {
        showSongMenu();
        subChoice = readMenuChoice("请选择操作：");
        if (subChoice == -1) {
            return 1;
        }
        if (subChoice == -2) {
            printf("无效的选择，请重新输入！\n");
            continue;
        }

        switch (subChoice) {
        case 1:  // 添加歌曲
            song = inputSong();
            if (song.name[0] == '\0') {
                return 1;  // 输入结束
            }
            addSongToList(songList, song);
            break;
        case 2:  // 删除歌曲
            if (!readLine("请输入要删除的歌曲名称：", name, sizeof(name))) {
                return 1;
            }
            deleteSongFromList(songList, name);
            break;
        case 3:  // 修改歌曲
            if (!readLine("请输入要修改的歌曲名称：", name, sizeof(name))) {
                return 1;
            }
            if (modifySongInList(*songList, name) < 0) {
                return 1;  // 输入结束
            }
            break;
        case 4:  // 查询歌曲
            if (!readLine("请输入要查询的歌曲名称：", name, sizeof(name))) {
                return 1;
            }
            {
                ListNode* found = findSongInList(*songList, name);
                if (found != NULL) {
                    printf("\n找到歌曲：\n");
                    printf("  名称：%s\n", found->song.name);
                    printf("  歌手：%s\n", found->song.artist);
                    printf("  专辑：%s\n", found->song.album);
                } else {
                    printf("未找到歌曲 \"%s\"！\n", name);
                }
            }
            break;
        case 5:  // 显示所有歌曲
            displayAllSongs(*songList);
            break;
        case 6:  // 按名称排序
            sortSongsByName(songList);
            break;
        case 0:  // 返回主菜单
            return 0;
        default:
            printf("无效的选择，请重新输入！\n");
        }
    }
}

static int handleQueueMenu(ListNode* songList, Queue* playQueue) {
    char name[MAX_NAME_LEN];
    int subChoice;

    for (;;) {
        showQueueMenu();
        subChoice = readMenuChoice("请选择操作：");
        if (subChoice == -1) {
            return 1;
        }
        if (subChoice == -2) {
            printf("无效的选择，请重新输入！\n");
            continue;
        }

        switch (subChoice) {
        case 1:  // 添加歌曲到播放队列
            if (!readLine("请输入要添加到播放队列的歌曲名称：", name, sizeof(name))) {
                return 1;
            }
            {
                ListNode* found = findSongInList(songList, name);
                if (found != NULL) {
                    enqueue(playQueue, found->song);
                } else {
                    printf("未找到歌曲 \"%s\"！请先在歌曲管理中添加该歌曲。\n", name);
                }
            }
            break;
        case 2:  // 显示播放队列
            displayQueue(playQueue);
            break;
        case 3:  // 清空播放队列
            clearQueue(playQueue);
            printf("播放队列已清空！\n");
            break;
        case 4:  // 随机打乱播放队列
            shuffleQueue(playQueue);
            break;
        case 0:  // 返回主菜单
            return 0;
        default:
            printf("无效的选择，请重新输入！\n");
        }
    }
}

// ==================== 第八阶段：主程序整合 ====================

int main(void) {
    ListNode* songList = NULL;  // 歌曲列表（链表）
    Queue playQueue;            // 播放队列
    Stack playHistory;          // 播放历史
    Song song;
    Song* randomSong;
    int choice;

    initQueue(&playQueue);
    initStack(&playHistory);
    srand((unsigned int)time(NULL));  // 初始化随机数种子

    printf("欢迎使用音乐播放器！\n");

    for (;;) {
        showMainMenu();
        choice = readMenuChoice("请选择操作：");
        if (choice == -1) {
            break;  // 输入结束，安全退出
        }
        if (choice == -2) {
            printf("无效的选择，请重新输入！\n");
            continue;
        }

        switch (choice) {
        case 1:  // 歌曲管理
            if (handleSongMenu(&songList)) {
                goto cleanup;
            }
            break;
        case 2:  // 播放队列管理
            if (handleQueueMenu(songList, &playQueue)) {
                goto cleanup;
            }
            break;
        case 3:  // 播放历史查看
            displayStack(&playHistory);
            break;
        case 4:  // 播放歌曲（从队列中播放）
            if (dequeue(&playQueue, &song)) {
                printf("\n正在播放：\n");
                printf("  名称：%s\n", song.name);
                printf("  歌手：%s\n", song.artist);
                printf("  专辑：%s\n", song.album);
                printf("播放完成！\n");
                push(&playHistory, song);  // 将播放的歌曲加入历史记录
            }
            break;
        case 5:  // 随机播放（从歌曲列表中随机选择）
            randomSong = getRandomSong(songList);
            if (randomSong != NULL) {
                printf("\n正在随机播放：\n");
                printf("  名称：%s\n", randomSong->name);
                printf("  歌手：%s\n", randomSong->artist);
                printf("  专辑：%s\n", randomSong->album);
                printf("播放完成！\n");
                push(&playHistory, *randomSong);  // 记入播放历史
            } else {
                printf("歌曲列表为空，无法随机播放！请先添加歌曲。\n");
            }
            break;
        case 0:  // 退出程序
            printf("感谢使用，再见！\n");
            goto cleanup;
        default:
            printf("无效的选择，请重新输入！\n");
        }
    }

cleanup:
    // 释放所有动态分配的内存
    while (songList != NULL) {
        ListNode* temp = songList;
        songList = songList->next;
        free(temp);
    }
    clearQueue(&playQueue);
    clearStack(&playHistory);
    return 0;
}
