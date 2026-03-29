#include <algorithm>
#include <cmath>
#include <cstdio>
using namespace std;
int n, q, a[1010], b[1010], c[1010]; // 编码，长度，需求码
int main()
{
	scanf("%d%d", &n, &q); // 输入

	for (int i = 1; i <= n; i++)
		scanf("%d", &a[i]); // 图书编码

	sort(a + 1, a + 1 + n); // 从小到大排序

	for (int i = 1; i <= q; i++)
		scanf("%d%d", &b[i], &c[i]); // 长度与需求码

	for (int i = 1; i <= q; i++) // q个需求码
	{

		int flag = 0; // 标记是否找到

		for (int j = 1; j <= n; j++) // n个图书编码

		{
			if (c[i] == a[j] % (int)pow(10, b[i]))
			{
				printf("%d\n", a[j]);
				flag = 1;
				break;
			}
		}
		if (flag == 0)
			printf("-1\n");
	}
}