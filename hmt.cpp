#include<stdio.h>
#include<time.h>
#include <string.h>
#include <conio.h>
#include<stdlib.h>
#include <windows.h>
#include<easyx.h>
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
    
    int medCount = 0, trashCount = 0, memberCount = 0, planCount = 0;     //数量初始化
    char password[30] = "123456"; // 初始密码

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

int main(void)
{
    
     int choice;
    SetConsoleOutputCP(65001);      //输入输出用UTF-8编码
    SetConsoleCP(65001);
    loadData();              

    login(); 
             
    todayReminder();                 
    for (;;)
    {
        printMainMenu();            
        choice = readInt();  //必须输入整数
        switch (choice)
        {
           
            case 6:  cleanExpired();   break;  
            case 7:  warningPage();    break; 
           
            case 10: changePassword(); break;  
           
            case 0:
                saveData();                      
                printf("  数据已保存，下次打开还在。再见！\n");
                return 0;
            default: printf("  没这个选项，重来。\n");
             pressAnyKey();
        }
    }
    return 0;
    
   
    
}
void login(void)                          /* A1 登录：开机先输密码，输对才进 */
{

    for(;;)
{printf("           ╔══════════════════════════════════════════════════════════════════════════╗\n");
printf("           ║                       欢迎使用药品管理系统                               ║\n");
printf("           ║  |       ┌───┐   ┌───┐        |     |     |          ┌────┐              ║\n");
printf("           ║  |       |   |   |   |        |           ┌────┐     |    |              ║\n");
printf("           ║  |       |   |   |   |    ┌───|     |     |    |     └────┘              ║\n");
printf("           ║  |       |   |   |   |    |   |     |     |    |          |              ║\n");
printf("           ║  └────   └───┘   └───└─   └───┘     |     |    |          |              ║\n");
printf("           ║                                                      ─────┘   。。。     ║\n") ;      
printf("           ║                         登入中。。。                                     ║\n");
printf("           ║                                                                          ║\n");
printf("           ╚══════════════════════════════════════════════════════════════════════════╝\n");
   
    printf("请输入密码：(初始密码为123456)\n");
    printf("(密码不超过18位数字或者字母)\n");
char a[30];
char b[30];
 strcpy(b, password);
char c;
int i=0;
    while(1)
    {
        
        c=getch();

       if(c=='\r' || c=='\n') break;
       if(i>=18) {
            printf("\n密码过长，请重新输入\n");
            i=0;
            continue;
        }
        if(c=='\b') {
            if(i>0)     //输入密码时显示*
            {
                i--;
                printf("\b \b");  // 删除一个星号
              continue;
            }
        }

        a[i]=c;
           putchar('*');

        i++;

    }
    a[i]='\0';
    

if(strcmp(a,b)==0) break;
else printf("\n密码错误,请重新输入\n");
initgraph(200,200,EX_SHOWCONSOLE | EX_NOCLOSE);  /* 建立一个200*200的窗口，EX_SHOWCONSOLE表示显示控制台 */
setbkcolor(WHITE);  /* 设置背景色为白色 */
cleardevice();  /* 清屏 */
IMAGE img;  /* 定义一个图像变量 */
loadimage(&img,"cross200.png");
putimage(0,0,&img);  /* 在窗口的左上角显示图像 */
 

Sleep(1000);

keybd_event(VK_MENU, 0, 0, 0);      // 按下 Alt（骗过系统）
keybd_event(VK_MENU, 0, 2, 0);      // 松开 Alt
SetForegroundWindow(GetConsoleWindow());

clearScreen(); 


}

}

  /* A1 改密码：登录后按 [10] 换新的 */
void changePassword(void)       
{
    clearScreen() ;
   for(;;)
   {
    printf("请输入旧密码：\n");
    char c;
    char a[30];
    int i=0;
    while(1)

    {
       
c=getch();
if(c=='\r' || c=='\n') break;
if(i>=18) {
            printf("\n密码过长，请重新输入\n");
            i=0;
            continue;
        }
if(c=='\b')
{
if(i>0)
{
    i--;
    printf("\b \b");
    continue;
}
}
a[i]=c;
putchar('*');
i++;

}
a[i]='\0';
if(strcmp(a,password)==0) break;
else printf("\n密码错误，请重新输入\n");
initgraph(200,200,EX_SHOWCONSOLE | EX_NOCLOSE);  /* 建立一个200*200的窗口，EX_SHOWCONSOLE表示显示控制台 */
setbkcolor(WHITE);  /* 设置背景色为白色 */
cleardevice();  /* 清屏 */
IMAGE img;  /* 定义一个图像变量 */
loadimage(&img,"cross200.png");
putimage(0,0,&img);  /* 在窗口的左上角显示图像 */
Sleep(1000);

keybd_event(VK_MENU, 0, 0, 0);      // 按下 Alt（骗过系统）
keybd_event(VK_MENU, 0, 2, 0);      // 松开 Alt
SetForegroundWindow(GetConsoleWindow());

clearScreen(); 
 

}
   

   for(;;) {

   char a[30];
    char b[30];
    
int i=0;
     printf("\n请输入新密码：\n");
     char c;
    while(1)
    {
        
        c=getch();
                            
        //输入密码时显示*
       if(c=='\r' || c=='\n') break;
if(i>=18) {
            printf("\n密码过长，请重新输入\n");
            i=0;
            continue;
        }
        if(c=='\b') {
            if(i>0)
            {
                i--;
                printf("\b \b");
              continue;
            }
        }
        a[i]=c;
           putchar('*');

        i++;

    }

    a[i]='\0';
    printf("\n");

    i=0;

        printf("请再输入一次\n");
   while(1)
    {
        
        c=getch();

        if(c=='\r' || c=='\n') break;
        if(i>=18) {
            printf("\n密码过长，请重新输入\n");
            i=0;
            continue;
        }
        if(c=='\b') {
            if(i>0)
            {
                i--;
                printf("\b \b");
                continue;
            }
        }
        b[i]=c;
 putchar('*');
        i++;

    }

    b[i]='\0';
printf("\n");


        if(strcmp(a,b)==0)
    {
strcpy(password, a);
saveData();
setColor(12);  //改变字体颜色
        printf("修改成功！请牢记！\n");
        initgraph(200,200,EX_SHOWCONSOLE | EX_NOCLOSE);  //initgraph(200,200,EX_SHOWCONSOLE | EX_NOCLOSE);* 建立一个200*200的窗口，EX_SHOWCONSOLE表示显示控制台 */
setbkcolor(WHITE);  /* 设置背景色为白色 */
cleardevice();  /* 清屏 */
IMAGE img;  /* 定义一个图像变量 */
loadimage(&img,"bingo.png");
putimage(0,0,&img);  /* 在窗口的左上角显示图像 */
 
Sleep(1000);

keybd_event(VK_MENU, 0, 0, 0);      // 按下 Alt（骗过系统）
keybd_event(VK_MENU, 0, 2, 0);      // 松开 Alt
SetForegroundWindow(GetConsoleWindow());
pressAnyKey();
        break;
    }
    else
    {
        setColor(14);
        printf("两次输入不一致\n");
initgraph(200,200,EX_SHOWCONSOLE | EX_NOCLOSE);  /* 建立一个200*200的窗口，EX_SHOWCONSOLE表示显示控制台 */
setbkcolor(WHITE);  /* 设置背景色为白色 */
cleardevice();  /* 清屏 */
IMAGE img;  /* 定义一个图像变量 */
loadimage(&img,"question200.png");
putimage(0,0,&img);  /* 在窗口的左上角显示图像 */

  Sleep(1000);

keybd_event(VK_MENU, 0, 0, 0);      // 按下 Alt（骗过系统）
keybd_event(VK_MENU, 0, 2, 0);      // 松开 Alt
SetForegroundWindow(GetConsoleWindow());
    }
     setColor(7);

clearScreen(); 

   }
 
}

     void printMainMenu(void)                  /* A3 主菜单：打印 11 个选项 */
{clearScreen() ;
    setColor(10);
    printf("家庭药品管理系统\n");
     setColor(7);
    printf("[1]添加药品\t");
      printf("[2]查看筛选\n");
        printf("[3]查询药品\t");
          printf("[4]修改药品\n");
            printf("[5]删除药品\t");
              printf("[6]一键清理\n");
                printf("[7]过期预警中心\t");
                  printf("[8]统计图表\n");
                    printf("[9]家人档案\t");
      printf("[10]修改密码\n");
      printf("[11]回收站\t");
      printf("[0]退出\n");
    
    
    
}
void saveData(void)         /* A2 存盘：把数据存入文件中 */
{
    FILE *f;        
    
    f=fopen("count.txt","w");
    if(f)                                              //存药品，回收站，成员，计划，数量
    {
        fprintf(f,"%d %d %d %d\n",medCount , trashCount , memberCount , planCount );
        fclose(f);
    }
    f=fopen("password.txt","w");    //存密码
    if(f)
    {
        fprintf(f,"%s", password);
        fclose(f);
        
    }
    
    
    f=fopen("medicine.txt","w");
    if(f)                                                //存药品
    {
        for(int i=0;i<medCount;i++)
       {
           
           fprintf(f,"%s %s %s %s %s %d %d %d %d\n",meds[i].name,meds[i].category,meds[i].unit,meds[i].location,meds[i].dosage,meds[i].quantity,meds[i].expYear,meds[i].expMonth,meds[i].expDay);
           
           
       }
       fclose(f);
    }
    f=fopen("trash.txt","w");
    if(f)                                                //存药品
    {
        for(int i=0;i<trashCount;i++)
       {
           
           fprintf(f,"%s %s %s %s %s %d %d %d %d\n",trash[i].name,trash[i].category,trash[i].unit,trash[i].location,trash[i].dosage,trash[i].quantity,trash[i].expYear,trash[i].expMonth,trash[i].expDay);
           
           
       }
       fclose(f);
    }

    
    f=fopen("plan.txt","w");
    if(f)                                                                 //存计划
    {
        for(int i=0;i< planCount;i++)
        {
            fprintf(f,"%s %s %s %s\n",plans[i].member,plans[i].time,plans[i].medName,plans[i].amount);
        }
        
        fclose(f);
    }
    
    f=fopen("member.txt","w");
    if(f)                                                       //存成员
    {
        for(int i=0;i<memberCount;i++)
        {
            fprintf(f,"%s %d\n",members[i].name,members[i].age);
        }
        fclose(f);
    }
}

void loadData(void)                      /* A2 读盘：开机把 6 个 txt 读回抽屉 */
{
    FILE *f;        
    
    f=fopen("count.txt","r");
    if(f)                                              //读药品，回收站，成员，计划，数量
    {
        fscanf(f,"%d %d %d %d\n",&medCount , &trashCount , &memberCount , &planCount );
        fclose(f);
    }
   
    f=fopen("password.txt","r");    //读密码
    if(f)
    {
        fscanf(f,"%s",password);
        fclose(f);
        
    }
    
    
    f=fopen("medicine.txt","r");
    if(f)                                                //读药品
    {
        for(int i=0;i<medCount;i++)
       {
           
           fscanf(f,"%s %s %s %s %s %d %d %d %d\n",meds[i].name,meds[i].category,meds[i].unit,meds[i].location,meds[i].dosage,&meds[i].quantity,&meds[i].expYear,&meds[i].expMonth,&meds[i].expDay);
           
           
       }
       fclose(f);
    }
    
    f=fopen("plan.txt","r");
    if(f)                                                                 //读计划
    {
        for(int i=0;i< planCount;i++)
        {
            fscanf(f,"%s %s %s %s\n",plans[i].member,plans[i].time,plans[i].medName,plans[i].amount);
        }
        
        fclose(f);
    }
    
    f=fopen("member.txt","r");
    if(f)                                                       //读成员
    {
        for(int i=0;i<memberCount;i++)
        {
            fscanf(f,"%s %d\n",members[i].name,&members[i].age);
        }
        fclose(f);
    }
    
    
    f=fopen("trash.txt","r");
    if(f)                                                //读回收站
    {
        for(int i=0;i<trashCount;i++)
       {
           
           fscanf(f,"%s %s %s %s %s %d %d %d %d\n",trash[i].name,trash[i].category,trash[i].unit,trash[i].location,trash[i].dosage,&trash[i].quantity,&trash[i].expYear,&trash[i].expMonth,&trash[i].expDay);
           
           
       }
       fclose(f);
    }
 
    
}
int  checkExpire(int y, int m, int d)    /* A5 算过期：还剩几天，负数 = 已过期 */
{
   time_t t=time(NULL);
   struct tm *p=localtime(&t);
   int ty=p->tm_year+1900;                //读入系统时间（以秒）
   int tm=p->tm_mon+1;
   int td=p->tm_mday;
      int yue[12]={31,28,31,30,31,30,31,31,30,31,30,31};
      
      int a1=0,a2=0;
      for(int i=1;i<ty;i++)
      {                          
          a1+=365;
          if(i%4==0&&i%100!=0||i%400==0) a1++;
      }
      for(int i=0;i<tm-1;i++)                           //计算保质期从零开始一共多少天
      {
          a1+=yue[i];
          if((ty%4==0&&ty%100!=0||ty%400==0)&&i==1) a1++;
      }
          a1+=td;
         
        for(int i=1;i<y;i++)
      {
          a2+=365;                                                                            
          if(i%4==0&&i%100!=0||i%400==0) a2++;            //计算今天从零开始一共多少天
      }
      for(int i=0;i<m-1;i++)
      {
          a2+=yue[i];
          if((y%4==0&&y%100!=0||y%400==0)&&i==1) a2++;
      }
          a2+=d;
      
      return a2-a1;             //剩多少天
      
      }

void cleanExpired(void)                  /* A7 一键清理：过期的挪进回收站 */
{

   
for(;;)
{clearScreen() ;
    char c;
printf("是否确定要一键删除过期药品？(y/n): ");
scanf(" %c",&c);
if(c=='y'||c=='Y')
{
printf("一键清理中。。。\n");
    int n=0,i;
    for( i=0;i<medCount;i++)
    {
        if(checkExpire(meds[i].expYear, meds[i].expMonth, meds[i].expDay)<0)
        {
printf("已过期药品：%s\n",meds[i].name);
printf("已过期%d天\n",-(checkExpire(meds[i].expYear, meds[i].expMonth, meds[i].expDay)));

            if(trashCount>=MAX_MED)
            
            {
                printf("回收站已满，无法清理\n");
               

initgraph(200,200,EX_SHOWCONSOLE | EX_NOCLOSE);  /* 建立一个200*200的窗口，EX_SHOWCONSOLE表示显示控制台 */
setbkcolor(WHITE);  /* 设置背景色为白色 */
cleardevice();  /* 清屏 */
IMAGE img;  /* 定义一个图像变量 */
loadimage(&img,"warning200.png");
putimage(0,0,&img);  /* 在窗口的左上角显示图像 */
                Sleep(1000);
              
               keybd_event(VK_MENU, 0, 0, 0);      // 按下 Alt（骗过系统）
keybd_event(VK_MENU, 0, 2, 0);      // 松开 Alt
SetForegroundWindow(GetConsoleWindow());
pressAnyKey();
                break;
            }
            
            trash[trashCount]=meds[i];
            trashCount++;
            n++;
            
            for(int j=i;j<medCount-1;j++)
            {
                meds[j]=meds[j+1];
             
                
            }
           medCount--;
           i--;
        
        }
        
    }
        printf("已一键清理%d种过期药品\n",n);
initgraph(200,200,EX_SHOWCONSOLE | EX_NOCLOSE);  /* 建立一个200*200的窗口，EX_SHOWCONSOLE表示显示控制台 */
setbkcolor(WHITE);  /* 设置背景色为白色 */
cleardevice();  /* 清屏 */
IMAGE img;  /* 定义一个图像变量 */
loadimage(&img,"bingo.png");
putimage(0,0,&img);  /* 在窗口的左上角显示图像 */
 clearInput();
         Sleep(1000);
         
        keybd_event(VK_MENU, 0, 0, 0);      // 按下 Alt（骗过系统）
keybd_event(VK_MENU, 0, 2, 0);      // 松开 Alt
SetForegroundWindow(GetConsoleWindow());
pressAnyKey();
break;
    }
        else if(c=='n'||c=='N')
        {
            printf("已取消一键清理\n");
            initgraph(200,200,EX_SHOWCONSOLE | EX_NOCLOSE);  /* 建立一个200*200的窗口，EX_SHOWCONSOLE表示显示控制台 */
setbkcolor(WHITE);  /* 设置背景色为白色 */
cleardevice();  /* 清屏 */
IMAGE img;  /* 定义一个图像变量 */
loadimage(&img,"ok200.png");
putimage(0,0,&img);  /* 在窗口的左上角显示图像 */
 clearInput();
  
             Sleep(1000);
             
             keybd_event(VK_MENU, 0, 0, 0);      // 按下 Alt（骗过系统）
keybd_event(VK_MENU, 0, 2, 0);      // 松开 Alt
SetForegroundWindow(GetConsoleWindow());
pressAnyKey();
        }
        else
        {
            printf("输入错误，请重新选择\n");
            clearInput();
            pressAnyKey();
        }

}
}

void warningPage(void)                   /* A6 预警中心：把快过期的列一页 */
{
  clearScreen();
    for(int i=0;i<medCount;i++)
    {
        setColor(10);
        if(checkExpire(meds[i].expYear, meds[i].expMonth, meds[i].expDay)>=0&&checkExpire(meds[i].expYear, meds[i].expMonth, meds[i].expDay)<=7)
        {
            printf("【快过期】    %s   还剩%d天，请注意！\n",meds[i].name,checkExpire(meds[i].expYear, meds[i].expMonth, meds[i].expDay));
        }
      
      else if(checkExpire(meds[i].expYear, meds[i].expMonth, meds[i].expDay)<0)
        {
             setColor(12);
            printf("【过期】    %s   已过期%d天，停止服用！\n",meds[i].name,-(checkExpire(meds[i].expYear, meds[i].expMonth, meds[i].expDay)));
        }  
  }
initgraph(200,200,EX_SHOWCONSOLE | EX_NOCLOSE);
setbkcolor(WHITE);
cleardevice();
IMAGE img;
loadimage(&img,"exclaim200.png");
putimage(0,0,&img);

    setColor(7);
    Sleep(1000);
    
    keybd_event(VK_MENU, 0, 0, 0);      // 按下 Alt（骗过系统）
keybd_event(VK_MENU, 0, 2, 0);      // 松开 Alt
SetForegroundWindow(GetConsoleWindow());
pressAnyKey();
}

void todayReminder(void)                  /* A4 今日提醒：开机提示谁过期 / 快过期 */
{
   setColor(10);
     printf("\n----------今日提醒----------\n"); 
    for(int i=0;i<medCount;i++)
    {
         setColor(12);
        if(checkExpire(meds[i].expYear, meds[i].expMonth, meds[i].expDay)<0)
        {
            printf("【已过期】    %s   已过期%d天\n",meds[i].name,-(checkExpire(meds[i].expYear, meds[i].expMonth, meds[i].expDay)));
        }
      if(checkExpire(meds[i].expYear, meds[i].expMonth, meds[i].expDay)>=0&&checkExpire(meds[i].expYear, meds[i].expMonth, meds[i].expDay)<=7)
        {
            printf("【快过期】    %s   还剩%d天，请注意！\n",meds[i].name,checkExpire(meds[i].expYear, meds[i].expMonth, meds[i].expDay));
        }
      
      
      
      
   
    }
    
    
      for(int i=0;i<planCount;i++)
    {
         setColor(14);
        printf("【服药】   %s   %s   %s   %s\n",plans[i].member,plans[i].time, plans[i].medName,plans[i].amount);
    }
       setColor(7);
       pressAnyKey();
   
    }