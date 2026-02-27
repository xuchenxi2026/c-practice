#define _CRT_SECURE_NO_WARNINGS



#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <assert.h>
#include <stdbool.h>

typedef int dlist_elem_t;

typedef struct dlist_node
{
    dlist_elem_t data;
    struct dlist_node* prev;
    struct dlist_node* next;
}dlist_node_t;

typedef struct
{
    dlist_node_t* head;
    dlist_node_t* tail;
    size_t size;
}dlist_t;

//初始化双向链表
int dlist_init(dlist_t* list)
{
    if (NULL == list) return -1;

    dlist_node_t* sentinel = (dlist_node_t*)malloc(sizeof(dlist_node_t));
    if (NULL == sentinel)
    {
        perror("malloc");
        return -1;
    }

    sentinel->prev = NULL;
    sentinel->next = NULL;
    sentinel->data = 0;

    list->head = sentinel;
    list->tail = sentinel;
    list->size = 0;
    return 0;
}

//尾插
int dlist_push_back(dlist_t* list, dlist_elem_t data)
{
    if (NULL == list) return -1;

    dlist_node_t* new_node = (dlist_node_t*)malloc(sizeof(dlist_node_t));
    if (NULL == new_node)
    {
        perror("malloc");
        return -1;
    }

    new_node->data = data;
    new_node->prev = list->tail;
    new_node->next = NULL;
    list->tail->next = new_node;

    list->tail = new_node;
    list->size++;
    return 0;
}

// 正向遍历打印
int dlist_print_forward(dlist_t* list)
{
    if (NULL == list || NULL == list->head) return -1;
    if (NULL == list->head->next)
    {
        printf("空链表");
        return -1;
    }

    dlist_node_t* current = list->head->next;
    while (current != NULL)
    {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
    return 0;
}

//清空链表
int dlist_clear(dlist_t* list)
{
    if (NULL == list || NULL == list->head) return -1;
    dlist_node_t* current = list->head->next;

    while (NULL != current)
    {
        dlist_node_t* back_current = current->next;
        free(current);
        current = back_current;
    }
    list->head->next = NULL;

    list->size = 0;
    list->tail = list->head;
    return 0;
}

//销毁链表
int dlist_destroy(dlist_t* list)
{
    if (NULL == list || NULL == list->head) return -1;
    if (dlist_clear(list) == -1) return -1;
    free(list->head);
    list->head = list->tail = NULL;
    list->size = 0;
    return 0;
}

//头插法
int dlist_push_front(dlist_t* list, dlist_elem_t data)
{
    if (NULL == list || NULL == list->head) return -1;
    dlist_node_t* new_node = (dlist_node_t*)malloc(sizeof(dlist_node_t));
    if (NULL == new_node)
    {
        perror("malloc");
        return -1;
    }
    new_node->data = data;

    new_node->next = list->head->next;
    list->head->next = new_node;
    if (NULL != new_node->next) new_node->next->prev = new_node;

    new_node->prev = list->head;
    if (NULL == new_node->next) list->tail = new_node;
    list->size++;
    return 0;
}

//尾删法
int dlist_pop_back(dlist_t* list, dlist_elem_t* data)
{
    if (NULL == list || NULL == list->head) return -1;
    if (NULL == list->head->next) return -1;
    dlist_node_t* new_tail = list->tail->prev;
    dlist_node_t* old_tail = list->tail;

    new_tail->next = NULL;
    if (data != NULL) *data = old_tail->data;

    free(old_tail);
    list->tail = new_tail;
    list->size--;

    return 0;
}
//头删法
int dlist_pop_front(dlist_t* list, dlist_elem_t* data)
{
    if (NULL == list || NULL == list->head) return -1;
    if (NULL == list->head->next) return -1;
    dlist_node_t* del_node = list->head->next;
    if (data != NULL) *data = del_node->data;

    list->head->next = del_node->next;
    if (del_node->next != NULL)del_node->next->prev = list->head;
    if (NULL == del_node->next) list->tail = list->head;
    free(del_node);
    list->size--;

    return 0;
}

// 辅助函数：检查链表内部一致性 (Debug 专用)
void dlist_assert_consistent(dlist_t* list) {
    if (!list || !list->head) return;

    // 1. 如果 size 为 0，head->next 必须为 NULL，tail 必须指向 head
    if (list->size == 0) {
        assert(list->head->next == NULL);
        assert(list->tail == list->head);
        return;
    }

    // 2. 正向遍历计数
    size_t count = 0;
    dlist_node_t* p = list->head->next;
    dlist_node_t* prev = list->head;

    while (p != NULL) {
        count++;
        // 检查双向链接是否对称
        assert(p->prev == prev);
        prev = p;
        p = p->next;
    }

    assert(count == list->size);
    assert(prev == list->tail); // 最后一个节点必须是 tail
    assert(list->tail->next == NULL);
}


int main() 
{
    dlist_t list;
    int val;
    int ret;

    printf(" 开始双向链表终极测试...\n\n");

    // ==========================================
    // 测试组 1: 初始化和空表操作
    // ==========================================
    printf("[1] 测试初始化和空表保护...\n");
    ret = dlist_init(&list);
    assert(ret == 0);
    dlist_assert_consistent(&list);

    // 空表删除应失败
    assert(dlist_pop_front(&list, &val) == -1);
    assert(dlist_pop_back(&list, &val) == -1);

    // 空表打印
    printf("    空表打印: ");
    dlist_print_forward(&list);

    // 空表清空应成功 (什么都不做)
    assert(dlist_clear(&list) == 0);
    dlist_assert_consistent(&list);
    printf("     通过\n\n");

    // ==========================================
    // 测试组 2: 单元素生命周期 (最易错边界)
    // ==========================================
    printf("[2] 测试单元素插入与删除...\n");

    // 尾插一个
    assert(dlist_push_back(&list, 100) == 0);
    assert(list.size == 1);
    assert(list.head->next->data == 100);
    assert(list.tail->data == 100); // tail 必须指向该节点
    dlist_assert_consistent(&list);

    // 头删这个 (变回空表)
    assert(dlist_pop_front(&list, &val) == 0);
    assert(val == 100);
    assert(list.size == 0);
    assert(list.tail == list.head); // tail 必须回归哨兵
    dlist_assert_consistent(&list);

    // 再头插一个
    assert(dlist_push_front(&list, 200) == 0);
    assert(list.size == 1);
    assert(list.tail->data == 200);

    // 尾删这个 (变回空表)
    assert(dlist_pop_back(&list, &val) == 0);
    assert(val == 200);
    assert(list.size == 0);
    dlist_assert_consistent(&list);
    printf("     通过\n\n");

    // ==========================================
    // 测试组 3: 双端混合插入 (队列/栈行为)
    // ==========================================
    printf("[3] 测试双端混合插入...\n");
    // 构造序列: 10 <- (头插) 20 <- (头插) 30
    // 预期内存顺序: [哨兵] <-> 30 <-> 20 <-> 10
    assert(dlist_push_back(&list, 10) == 0);
    assert(dlist_push_front(&list, 20) == 0);
    assert(dlist_push_front(&list, 30) == 0);

    assert(list.size == 3);
    assert(list.head->next->data == 30); // 头
    assert(list.tail->data == 10);       // 尾
    dlist_assert_consistent(&list);

    printf("    当前链表: ");
    dlist_print_forward(&list); // 应输出: 30 20 10
    printf("     通过\n\n");

    // ==========================================
    // 测试组 4: 双端混合删除
    // ==========================================
    printf("[4] 测试双端混合删除...\n");

    // 从头删 (应得 30)
    assert(dlist_pop_front(&list, &val) == 0);
    assert(val == 30);
    assert(list.size == 2);
    assert(list.head->next->data == 20);
    dlist_assert_consistent(&list);

    // 从尾删 (应得 10)
    assert(dlist_pop_back(&list, &val) == 0);
    assert(val == 10);
    assert(list.size == 1);
    assert(list.tail->data == 20);
    dlist_assert_consistent(&list);

    // 再删一个 (应得 20, 变空)
    assert(dlist_pop_front(&list, &val) == 0);
    assert(val == 20);
    assert(list.size == 0);
    dlist_assert_consistent(&list);
    printf("     通过\n\n");

    // ==========================================
    // 测试组 5: 大量数据压力测试
    // ==========================================
    printf("[5] 测试大量数据 (1000 个)...\n");
    for (int i = 0; i < 1000; i++) {
        assert(dlist_push_back(&list, i) == 0);
    }
    assert(list.size == 1000);
    assert(list.head->next->data == 0);
    assert(list.tail->data == 999);
    dlist_assert_consistent(&list);

    // 反向验证删除
    for (int i = 999; i >= 0; i--) {
        assert(dlist_pop_back(&list, &val) == 0);
        assert(val == i);
    }
    assert(list.size == 0);
    dlist_assert_consistent(&list);
    printf("     通过\n\n");

    // ==========================================
    // 测试组 6: 健壮性测试 (NULL 指针保护)
    // ==========================================
    printf("[6] 测试健壮性 (NULL 指针保护)...\n");
    assert(dlist_push_front(NULL, 1) == -1);
    assert(dlist_pop_back(NULL, &val) == -1);
    assert(dlist_clear(NULL) == -1);
    assert(dlist_destroy(NULL) == -1);

    // 传 NULL 作为数据输出指针 (应只删不取，不崩溃)
    dlist_push_back(&list, 999);
    assert(dlist_pop_back(&list, NULL) == 0); // 关键测试
    assert(list.size == 0);
    printf("     通过\n\n");

    // ==========================================
    // 测试组 7: 销毁与重复销毁
    // ==========================================
    printf("[7] 测试销毁...\n");
    dlist_push_back(&list, 1);
    dlist_push_back(&list, 2);
    assert(dlist_destroy(&list) == 0);
    assert(list.head == NULL);
    assert(list.tail == NULL);

    // 重复销毁应失败
    assert(dlist_destroy(&list) == -1);
    printf("     通过\n\n");

    printf(" 恭喜！所有测试通过！链表坚如磐石！\n");

    return 0;
}