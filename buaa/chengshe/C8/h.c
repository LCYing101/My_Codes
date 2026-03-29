#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100000
#define MAX_NAME_LEN 25
#define ID_CARD_LEN 19

// 学生结构体
typedef struct {
    char name[MAX_NAME_LEN];
    char id_card[ID_CARD_LEN];
    int gender;       // 0:女, 1:男（根据身份证第17位）
    int region;       // 出生地编号（前6位）
    int birthday;     // 生日（7-14位）
    int sequence;     // 顺序码（15-17位）
} Student;

// 从身份证号提取信息
void extract_info(Student *stu) {
    char *id = stu->id_card;
    int gender_digit = id[16] - '0';
    stu->gender = (gender_digit % 2 == 0) ? 0 : 1; // 偶数女，奇数男
    char region_str[7] = {0};
    strncpy(region_str, id, 6);
    stu->region = atoi(region_str);
    char birthday_str[9] = {0};
    strncpy(birthday_str, id + 6, 8);
    stu->birthday = atoi(birthday_str);
    char sequence_str[4] = {0};
    strncpy(sequence_str, id + 14, 3);
    stu->sequence = atoi(sequence_str);
}
int compare_students(const void *a, const void *b) {
    const Student *stu1 = (const Student *)a;
    const Student *stu2 = (const Student *)b;
    if (stu1->gender != stu2->gender) {
        return stu1->gender - stu2->gender; // 女(0) < 男(1)，所以女生在前
    }
    if (stu1->region != stu2->region) {
        return stu1->region - stu2->region;
    }
    if (stu1->birthday != stu2->birthday) {
        return stu1->birthday - stu2->birthday;
    }
    return stu1->sequence - stu2->sequence;
}
Student students[100005];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%s %s", students[i].name, students[i].id_card);
        extract_info(&students[i]);
    }
    qsort(students, n, sizeof(Student), compare_students);
    int student_id_base = 25700001;
    for (int i = 0; i < n; i++) {
        printf("257%05d %s\n", student_id_base + i - 25700000, students[i].name);
    }
    return 0;
}