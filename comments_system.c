#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 20
#define MAX_CONTENT 100

// 评论节点（多叉树节点）
typedef struct Comment {
    int id;
    char username[MAX_NAME];
    char content[MAX_CONTENT];
    struct Comment *first_child;  // 第一个子回复
    struct Comment *next_sibling; // 同层下一条评论
} Comment;

int global_id = 1;  // 自增评论ID

// 创建一条新评论
Comment
* create_comment(const char *name, const char *text) {
    Comment 
*new_node = (Comment*)malloc(sizeof(Comment));
    new_node
->id = global_id++;
    strncpy(new_node->username, name, MAX_NAME - 1);
    strncpy(new_node->content, text, MAX_CONTENT - 1);
    new_node
->first_child = NULL;
    new_node
->next_sibling = NULL;
    return new_node;
}

// 给父节点添加子回复（追加到子链表末尾）
void add_reply(Comment *parent, Comment *child) {
    if (parent->first_child == NULL) {
        parent
->first_child = child;
        return;
    }
    Comment 
*p = parent->first_child;
    while (p->next_sibling != NULL) {
        p 
= p->next_sibling;
    }
    p
->next_sibling = child;
}

// 递归打印评论，level 控制缩进，模拟嵌套楼中楼
void print_comments(Comment *node, int level) {
    if (node == NULL) return;
    // 输出缩进
    for (int i = 0; i < level; i++) {
        printf("    ");
    }
    printf("[ID:%d] %s：%s\n", node->id, node->username, node->content);
    // 先打印子回复
    print_comments(node->first_child, level + 1);
    // 再打印同层下一条
    print_comments(node->next_sibling, level);
}

// 根据ID查找评论节点
Comment
* find_comment(Comment *root, int target_id) {
    if (root == NULL) return NULL;
    if (root->id == target_id) return root;
    Comment 
*res = find_comment(root->first_child, target_id);
    if (res != NULL) return res;
    return find_comment(root->next_sibling, target_id);
}

// 递归释放内存
void free_tree(Comment *node) {
    if (node == NULL) return;
    free_tree(node->first_child);
    free_tree(node->next_sibling);
    free(node);
}

int main(void) {
    Comment 
*root = NULL;
    int op;
    char name[MAX_NAME], content[MAX_CONTENT];
    int pid;

    printf("===== 抖音评论系统（多叉树）=====\n");
    printf("1. 发布主评论\n");
    printf("2. 回复某条评论\n");
    printf("3. 查看全部评论\n");
    printf("4. 根据ID查找评论\n");
    printf("0. 退出\n");

    while (1) {
        printf("\n请输入操作：");
        scanf("%d", &op);
        getchar(); // 吸收换行

        if (op == 0) break;
        else if (op == 1) {
            printf("输入用户名：");
            fgets(name, MAX_NAME, stdin);
            name
[strcspn(name, "\n")] = '\0';
            printf("输入评论内容：");
            fgets(content, MAX_CONTENT, stdin);
            content
[strcspn(content, "\n")] = '\0';
            Comment 
*new_c = create_comment(name, content);
            if (root == NULL) {
                root 
= new_c;
            } else {
                // 主评论挂在根的兄弟链
                Comment 
*p = root;
                while (p->next_sibling != NULL)
                    p 
= p->next_sibling;
                p
->next_sibling = new_c;
            }
            printf("发布成功，评论ID：%d\n", new_c->id);
        } else if (op == 2) {
            printf("要回复的评论ID：");
            scanf("%d", &pid);
            getchar();
            Comment 
*parent = find_comment(root, pid);
            if (parent == NULL) {
                printf("未找到该评论！\n");
                continue;
            }
            printf("你的用户名：");
            fgets(name, MAX_NAME, stdin);
            name
[strcspn(name, "\n")] = '\0';
            printf("回复内容：");
            fgets(content, MAX_CONTENT, stdin);
            content
[strcspn(content, "\n")] = '\0';
            Comment 
*reply = create_comment(name, content);
            add_reply(parent, reply);
            printf("回复成功，回复ID：%d\n", reply->id);
        } else if (op == 3) {
            printf("\n-------- 评论列表 --------\n");
            print_comments(root, 0);
        } else if (op == 4) {
            printf("输入要查找的评论ID：");
            scanf("%d", &pid);
            Comment 
*ret = find_comment(root, pid);
            if (ret) {
                printf("找到：[%d] %s -> %s\n", ret->id, ret->username, ret->content);
            } else {
                printf("不存在该评论\n");
            }
        } else {
            printf("无效操作\n");
        }
    }
    free_tree(root);
    printf("程序退出\n");
    return 0;
}