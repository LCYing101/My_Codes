#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 定义图书信息结构体
typedef struct
{
    char title[55];     // 书名，最大50字符
    char author[25];    // 作者，最大20字符
    char publisher[35]; // 出版社，最大30字符
    char date[15];      // 出版日期，最大10字符
} Book;

Book books[505];
int book_cnt = 0;
int compare_books(const void *a, const void *b)
{
    Book *bookA = (Book *)a;
    Book *bookB = (Book *)b;
    return strcmp(bookA->title, bookB->title);
}
void init()
{
    FILE *fp = fopen("books.txt", "r");
    while (fscanf(fp, "%s %s %s %s",
                  books[book_cnt].title,
                  books[book_cnt].author,
                  books[book_cnt].publisher,
                  books[book_cnt].date) == 4)
        book_cnt++;
    fclose(fp);
    qsort(books, book_cnt, sizeof(Book), compare_books);
}
void save_books()
{
    FILE *fp = fopen("ordered.txt", "w");

    for (int i = 0; i < book_cnt; i++)
    {
        fprintf(fp, "%-50s%-20s%-30s%-10s\n",
                books[i].title, books[i].author, books[i].publisher, books[i].date);
    }
    fclose(fp);
}

int main()
{
    init();

    int cmd;
    char keyword[55];

    while (scanf("%d", &cmd) == 1)
    {
        if (cmd == 0)
        {
            // 保存更新后的信息并退出
            save_books();
            break;
        }
        else if (cmd == 1)
        {
            // 录入新书
            scanf("%s %s %s %s",
                  books[book_cnt].title,
                  books[book_cnt].author,
                  books[book_cnt].publisher,
                  books[book_cnt].date);
            book_cnt++;
            qsort(books, book_cnt, sizeof(Book), compare_books);
        }
        else if (cmd == 2)
        {
            // 查找图书
            scanf("%s", keyword);
            for (int i = 0; i < book_cnt; i++)
            {
                if (strstr(books[i].title, keyword) != NULL)
                {
                    printf("%-50s%-20s%-30s%-10s\n",
                           books[i].title, books[i].author, books[i].publisher, books[i].date);
                }
            }
        }
        else if (cmd == 3)
        {
            // 操作 3：删除图书
            scanf("%s", keyword);
            for (int i = 0; i < book_cnt;)
            {
                if (strstr(books[i].title, keyword) != NULL)
                {
                    for (int j = i; j < book_cnt - 1; j++)
                    {
                        books[j] = books[j + 1];
                    }
                    book_cnt--;
                }
                else
                {
                    i++;
                }
            }
        }
    }

    return 0;
}