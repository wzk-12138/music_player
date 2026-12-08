#include <stdio.h>   // 用于输入输出（printf, scanf, fgets等）
#include <stdlib.h>  // 用于动态内存分配（malloc, free）
#include <string.h>  // 用于字符串操作（strcpy, strcmp, strlen等）
#include <time.h>    // 用于随机数生成（time, srand, rand）

#define MAX_NAME_LEN 100      // 歌曲名称最大长度
#define MAX_ARTIST_LEN 100    // 歌手名称最大长度
#define MAX_ALBUM_LEN 100     // 专辑名称最大长度

// Model: 歌曲结构体
typedef struct Song {
    char name[MAX_NAME_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
    int duration;  // 单位为秒
} Song;

// 链表节点（用于存储歌曲列表）
typedef struct ListNode {
    Song song;              // 存储歌曲信息
    struct ListNode* next;  // 指向下一个节点的指针
} ListNode;

// 队列节点（用于播放队列）
typedef struct QueueNode {
    Song song;
    struct QueueNode* next;
} QueueNode;

// 队列结构
typedef struct {
    QueueNode* front;  // 队头指针
    QueueNode* rear;   // 队尾指针
    int size;          // 队列大小
} Queue;

// 栈节点（用于播放历史）
typedef struct StackNode {
    Song song;
    struct StackNode* next;
} StackNode;

// 栈结构
typedef struct {
    StackNode* top;  // 栈顶指针
    int size;        // 栈大小
} Stack;

// 创建链表节点
ListNode* createListNode(Song song) {
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    node->song = song;
    node->next = NULL;
    
    return node;
}

// 在链表末尾添加歌曲
void addSongToList(ListNode** head, Song song) {
    ListNode* newNode = createListNode(song);
    if (newNode == NULL) return;
    
    if (*head == NULL) {
        // 如果链表为空，新节点成为头节点
        *head = newNode;
    } else {
        // 如果链表不为空，找到最后一个节点
        ListNode* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        // 将新节点连接到链表末尾
        current->next = newNode;
    }
    printf("歌曲 \"%s\" 添加成功！\n", song.name);
}

// 根据名称查找歌曲
ListNode* findSongInList(ListNode* head, char* name) {
    ListNode* current = head;
    while (current != NULL) {
        if (strcmp(current->song.name, name) == 0) {
            return current;  // 找到匹配的歌曲
        }
        current = current->next;
    }
    return NULL;  // 未找到
}

// 根据名称删除歌曲. 返回0：代表删除失败；返回1：删除成功
int deleteSongFromList(ListNode** head, char* name) {
    if (*head == NULL) {
        printf("Song List is Empty ！\n");
        return 0;
    }
    
    ListNode* current = *head;
    ListNode* prev = NULL;
    
    // 如果删除的是头节点
    if (strcmp(current->song.name, name) == 0) {
        *head = current->next;
        free(current);
        printf("Song \"%s\" Delete Sucess！\n", name);
        return 1;
    }
    
    // 查找要删除的节点
    while (current != NULL && strcmp(current->song.name, name) != 0) {
        prev = current;
        current = current->next;
    }
    // 异常判断，当前的歌是最后一个空指针
    if (current == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }
    
    // 删除节点：将前一个节点的next指向当前节点的next
    prev->next = current->next;
    free(current);
    printf("歌曲 \"%s\" 删除成功！\n", name);
    
    return 1;
}

// 显示所有歌曲
void displayAllSongs(ListNode* head) {
    if (head == NULL) {
        printf("歌曲列表为空！\n");
        return;
    }
    
    printf("\n========== 歌曲列表 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");
    
    int index = 1;
    ListNode* current = head;
    // 遍历链表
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

// 修改歌曲信息
int modifySongInList(ListNode* head, char* name) {
    ListNode* node = findSongInList(head, name);
    if (node == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }
    
    printf("当前歌曲信息：\n");
    printf("  名称：%s\n", node->song.name);
    printf("  歌手：%s\n", node->song.artist);
    printf("  专辑：%s\n", node->song.album);
    printf("\n请输入新的信息：\n");
    
    // 读取新名称
    printf("新名称（直接回车保持原值）：");
    char newName[MAX_NAME_LEN];
    fgets(newName, MAX_NAME_LEN, stdin);
    newName[strcspn(newName, "\n")] = 0;  // 移除换行符
    if (strlen(newName) > 0) {
        strcpy(node->song.name, newName);
    }
    
    // 类似地处理歌手和专辑...
    
    printf("修改成功！\n");
    return 1;
}

// 按名称排序（冒泡排序）
void sortSongsByName(ListNode** head) {
    if (*head == NULL || (*head)->next == NULL) {
        return;  // 空链表或只有一个节点，无需排序
    }
    
    int swapped;
    ListNode* ptr1;
    ListNode* lptr = NULL;
    
    do {
        swapped = 0;
        ptr1 = *head;
        
        while (ptr1->next != lptr) {
            if (strcmp(ptr1->song.name, ptr1->next->song.name) > 0) {
                // 交换歌曲数据（不交换节点，只交换数据）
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

void freeSongList(ListNode** head) {
    ListNode* current = *head;
    while (current != NULL) {
        ListNode* next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}

int main(void) {
    ListNode* head = NULL;

    Song s1 = {"晴天", "周杰伦", "叶惠美"};
    Song s2 = {"七里香", "周杰伦", "七里香"};
    Song s3 = {"告白气球", "周杰伦", "周杰伦的床边故事"};

    addSongToList(&head, s1);
    addSongToList(&head, s2);
    addSongToList(&head, s3);
    displayAllSongs(head);

    sortSongsByName(&head);
    displayAllSongs(head);

    deleteSongFromList(&head, "七里香");
    displayAllSongs(head);

    freeSongList(&head);
    return 0;
}
