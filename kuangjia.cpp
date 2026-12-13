#include<stdio.h>
#include<time.h>
#include <string.h>
#include <conio.h>
#include<stdlib.h>
#include <windows.h>
#define MAX_MED 100
#define MAX_MEMBER 20  //宏定义最大数量
#define MAX_PLAN 50

    struct Medicine {
    char name[50], category[20], unit[10], location[20], dosage[50];
    int  quantity, expYear, expMonth, expDay;                                          //药品档案
};
struct Member { char name[20]; int age; };       //成员档案
struct Plan   { char member[20], time[10], medName[50], amount[10]; };     //计划

    struct Medicine meds[MAX_MED], trash[MAX_MED];
struct Member   members[MAX_MEMBER];                              //创建数组
struct Plan     plans[MAX_PLAN];
    
    int medCount = 0, trashCount = 0, memberCount = 0, planCount = 0;      //数量初始化
    
    //提前写好的共用工具
// 换字颜色：12 红 / 10 绿 / 14 黄 / 7 白（正常）
void setColor(int c)      { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c); }
// 清屏
void clearScreen()        { system("cls"); }
//  清掉键盘里没读完的剩渣
void clearInput()         { int c; while ((c = getchar()) != '\n' && c != EOF) {} }
// 暂停等敲键，防黑框一闪就回菜单
void pressAnyKey()        { printf("\n  按任意键返回..."); getch(); printf("\n"); }
// 读一个整数，输错会让他重输
int  readInt() {
    int x;
    while (scanf("%d", &x) != 1) { clearInput(); printf("  要输数字，再来一次："); }
    clearInput();
    return x;
}
// 往 log.txt 追一行记录，文件自动建 
void writeLog(const char *msg) {
    FILE *f = fopen("log.txt", "a");
    if (f) { fprintf(f, "%s\n", msg); fclose(f); }
}
    //声明全部函数
    void login(void);                          // A1 登录
void changePassword(void);                 // A1 改密码 
void saveData(void);                       //A2 存盘
void loadData(void);                       // A2 读盘
void printMainMenu(void);                  // A3 主菜单
void todayReminder(void);                  // A4 今日提醒：开机提示谁过期 / 快过期 
int  checkExpire(int y, int m, int d);     // A5 算过期：还剩几天
void warningPage(void);                    // A6 预警中心：把快过期的列一页 
void cleanExpired(void);                   // A7 一键清理：过期的挪进回收站 
void addMedicine(void);                    // B1 添加药品：能反复加
void editMedicine(void);                   // B2 修改药品：按名字找到再改 
void deleteMedicine(void);                 //B3 删除药品：找到后挪进回收站 
void recycleBinMenu(void);                 // B4 回收站：看名单 / 恢复 / 彻底清空 
void searchMedicine(void);                 // C1 查询药品：按名字找
void sortMenu(void);                       //C2 排序：按名称 / 数量 / 到期排 
void filterMenu(void);                     // C2 查看筛选：只显示，不改数据 
void statsPage(void);                      // C3 统计图表：数量 / 类别 / 快过期 
void showLogo(void);                       // C4 开机 logo
void printMedTable(void);                  // C4 药品表格：画成带框的整齐表格 
void memberMenu(void);                     // D1 家人档案：加 / 看 / 删家人 
void planMenu(void);                       // D2 服药计划：谁几点吃哪个药 
void familyMenu(void);                     // D2 家人 + 计划的总入口 
int  wantQuit(const char *s);              // D3 问要不要退出：输 0 = 退出 
int  askNumber(const char *hint, int *out); // D3 读一个数：输 0 = 反悔，不改数据 
void pageHint(void);                       // D3 每页底下那行提示：按 0 返回 
int  askAgain(const char *what);           //D3 做完问要不要继续：1 = 再来一次 

int main(void)
{
    
     int choice;
    SetConsoleOutputCP(65001);      //输入输出用UTF-8编码
    SetConsoleCP(65001);
    loadData();              
    showLogo();                      
    login();                        
                       
    todayReminder();                 
    for (;;)
    {
        printMainMenu();            
        choice = readInt();  //必须输入整数
        switch (choice)
        {
            case 1:  addMedicine();    break;  
            case 2:  filterMenu();     break;  
            case 3:  searchMedicine(); break; 
            case 4:  editMedicine();   break; 
            case 5:  deleteMedicine(); break;   
            case 6:  cleanExpired();   break;  
            case 7:  warningPage();    break; 
            case 8:  statsPage();      break;  
            case 9:  familyMenu();     break;  
            case 10: changePassword(); break;  
            case 11: recycleBinMenu(); break;  
            case 0:
                saveData();                      
                printf("  数据已保存，下次打开还在。再见！\n");
                return 0;
            default: printf("  没这个选项，重来。\n");
        }
    }
    return 0;
    
   
    
}


void login(void)                          /* A1 登录：开机先输密码，输对才进 */
{
printf()









    for(;;)
{
    printf("请输入密码：（初始密码为123456）\n");
    printf("（密码为不超过18位的数字或者字母）\n");
char a[30];
char b[30]="123456";
char c;

int i=0;
    while(1)
    {

        c=getch();

        if(c=='\r') break;
        if(c=='\b') {
            if(i>0)     //输入密码时显示*
            {
                i--;
              continue;
            }
        }
        a[i]=c;
           putchar('*');

        i++;

    }
    a[i]='\0';
    

if(strcmp(a,b)==0) break;

}

}