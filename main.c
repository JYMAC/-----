#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdint.h>
#include<malloc.h>
#include<stdbool.h>
#include<stdlib.h>

/** Book 图书结构 */
typedef struct Book
{
	uint64_t	isdn;		//编号
	char		name[32];	//书名
	char		author[32];	//作者
	char		phouse[32];	//出版社
	size_t		amount;		//藏书量

	struct Book* next;				//指向后继结点的指针
}Book;
static char book_buf[BUFSIZ];
Book* CreateBook()
{
	Book* book = calloc(1, sizeof(Book));
	if (!book)
	{
		return NULL;
	}
	return book;
}
const char* Book_header()
{
	sprintf(book_buf,"%-10s %-15s %-10s %-12s %s", "书号", "书名", "作者", "出版社", "藏书量");
	return book_buf;
}
const char* Book_toString(Book* pthis)
{
	sprintf(book_buf,"%-10llu %-15s %-10s %-12s %llu", pthis->isdn, pthis->name, pthis->author, pthis->phouse, pthis->amount);
	return book_buf;
}
Book* Book_fromString(const char* str)
{
	Book* book = calloc(1, sizeof(Book));
	if (!book)
	{
		return NULL;
	}
	if (5 != sscanf(str, "%llu\t%s\t%s\t%s\t%llu", &book->isdn, book->name, book->author, book->phouse, &book->amount))
	{
		free(book);
		return NULL;
	}
	return book;
}

/** BookManager 图书管理 */
typedef struct BookManager
{
	size_t size;	//统计一下存了多少种书
	Book* front;	//链表头指针
	Book* tail;		//链表尾指针
}BookManager;
//初始化管理系统
void BookManager_init(BookManager* pthis)
{
	pthis->front = pthis->tail = NULL;
	pthis->size = 0;
}
//销毁管理系统
void BookManager_clean(BookManager* pthis)
{
	if (pthis->size == 0)
		return;
	//遍历链表
	Book* delNode = NULL;
	Book* curNode = pthis->front;
	while (curNode)
	{
		delNode = curNode;
		curNode = curNode->next;
		free(delNode);
	}
}
//从文件里面读取图书信息
void BookManager_load(BookManager* pthis, const char* file)
{
	FILE* fp = fopen(file, "r");
	if (!fp)
	{
		perror("文件打开失败");
		return;
	}

	char buf[BUFSIZ];
	//读取表头并丢弃
	fgets(buf, BUFSIZ, fp);

	//读取数据
	while (!feof(fp))
	{
		//读取一行
		if (!fgets(buf, BUFSIZ, fp))
			break;
		//把字符串转成book对象
		Book* book =  Book_fromString(buf);
		//如果转换失败，继续往下读取
		if (!book)
			continue;
		//开始插入数据
		if (pthis->size == 0)
		{
			pthis->front = pthis->tail = book;
			pthis->size++;
		}
		else
		{
			pthis->tail->next = book;
			pthis->tail = book;
			pthis->size++;
		}
	}
	fclose(fp);
}
//显示所有图书信息
void BookManager_print(BookManager* pthis)
{
	if (pthis->size == 0)
		return;
	printf("%s\n", Book_header());

	size_t count = 0;
	Book* curNode = pthis->front;
	while (curNode)
	{
		count += curNode->amount;
		printf("%s\n", Book_toString(curNode));
		curNode = curNode->next;
	}
	printf("共 %llu 种，共 %llu 本\n", pthis->size, count);
}
//添加图书
void BookManager_add(BookManager* pthis)
{
	printf("请输入图书信息(书号、书名、作者、出版社、藏书量):");
	Book* book = CreateBook();
	while (5 != scanf("%llu %s %s %s %llu", &book->isdn, book->name, book->author, book->phouse, &book->amount))
	{
		printf("输入错误，请重新输入:");
		while (getchar() != '\n');
	}

	//插入数据
	if (pthis->size == 0)
	{
		pthis->front = pthis->tail = book;
		pthis->size++;
	}
	else
	{
		pthis->tail->next = book;
		pthis->tail = book;
		pthis->size++;
	}
}
//删除图书
void BookManager_del(BookManager* pthis)
{
	if (pthis->size == 0)
		return;
	printf("输入书号>");
	uint64_t isbn = 0;
	scanf("%llu", &isbn);

	//找一下有没有这本书
	Book* prevNode = pthis->front;
	Book* curNode = pthis->front;
	while (curNode)
	{
		if (curNode->isdn == isbn)
		{
			Book* delNode = curNode;

			//如果是第一个节点
			if (pthis->front == curNode)
			{
				pthis->front = delNode->next;
				if (pthis->front == NULL)
					pthis->tail = pthis->front;
			}
			//如果是最后一个
			else if (delNode->next == NULL)
			{
				prevNode->next = NULL;
				pthis->tail = prevNode;
			}
			else
			{
				prevNode = delNode->next;
			}

			pthis->size--;
			//curNode = delNode->next;
			free(delNode);
			break;
		}
		//else
		//{
			prevNode = curNode;
			curNode = curNode->next;
		//}
	}

}
//查找图书
Book* BookManager_find(BookManager* pthis, uint64_t isbn)
{
	if (pthis->size == 0)
		return NULL;
	Book* curNode = pthis->front;
	while (curNode)
	{
		if (curNode->isdn == isbn)
		{
			return curNode;
		}
		curNode = curNode->next;
	}
	return  NULL;
}
//修改图书
int modifyMenu();
void BookManager_modify(BookManager* pthis)
{
	bool isRunning = true;
	while (isRunning)
	{
		system("cls");
		int op = modifyMenu();
		switch (op)
		{
		case 0:
			isRunning = false;
			break;
		case 1:
		{
			printf("输入要修改的图书书号>");
			uint64_t isbn;
			scanf("%llu", &isbn);
			Book* book =  BookManager_find(pthis, isbn);
			if (book)
			{
				printf("请输入图书信息(书名、作者、出版社、藏书量):");
				if (4 == scanf("%s %s %s %llu", book->name, book->author, book->phouse, &book->amount))
				{
					printf("图书修改成功>%s\n", Book_toString(book));
				}
			}
			else
			{
				printf("书号为 %llu 的图书不存在QAQ!!!\n", isbn);
			}
			break;
		}
		case 2:
			break;
		case 3:
			break;
		case 4:
			break;
		case 5:
			break;
		}
		system("pause");
	}
}

//主菜单
int mainMenu()
{
	printf("********图书管理系统********\n");
	printf("*       1,查看图书         *\n");
	printf("*       2,添加图书         *\n");
	printf("*       3,删除图书         *\n");
	printf("*       4,修改图书         *\n");
	printf("*       0,退出系统         *\n");
	printf("****************************\n");

	int op = -1;
	printf("select>");
	scanf("%d", &op);
	return op;
}
//删除菜单
int modifyMenu()
{
	printf("**********修改图书**********\n");
	printf("*         1,修改所有        *\n");
	printf("*         2,修改书名        *\n");
	printf("*         3,修改作者        *\n");
	printf("*         4,修改出版社      *\n");
	printf("*         5,修改藏书量      *\n");
	printf("*         0,返回上级菜单    *\n");
	printf("****************************\n");

	int op = -1;
	printf("select>");
	scanf("%d", &op);
	return op;
}

int main()
{
	BookManager bManager;
	BookManager_init(&bManager);
	BookManager_load(&bManager, "books.txt");
	//BookManager_print(&bManager);

	bool isRunning = true;
	while (isRunning)
	{
		system("cls");
		int op = mainMenu();
		switch (op)
		{
		case 0:		//退出系统
			isRunning = false;
			break;
		case 1:		//查看图书
			BookManager_print(&bManager);
			break;
		case 2:		//添加图书
			BookManager_add(&bManager);
			break;
		case 3:		//删除图书
			BookManager_del(&bManager);
			break;
		case 4:		//修改图书
			BookManager_modify(&bManager);
			break;
		}
		if(op != 0)
			system("pause");
	}

	BookManager_clean(&bManager);
	/*
	Book book = { 250,"狂人被日记","我不是鲁迅","一锅炖不下",3 };
	Book kunkun = { 251,"鸡你太美","蔡坤坤","黑子出版社",50000000 };

	//输出图书信息
	printf("%s\n", Book_header());
	printf("%s\n", Book_toString(&book));
	printf("%s\n", Book_toString(&kunkun));
	
	const char* maye = "9527 逃学威龙 周星星 未知 500";
	printf("%s\n", Book_toString(Book_fromString(maye)));
	*/
	return 0;
}