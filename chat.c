#include<stdio.h>
#include<conio.h>  
#include<string.h>
#include<Windows.h>     //(window API) console, handling files/creating windows.
#include<time.h>
#define ESC 27
char user_input[100];
int main()
{
    time_t currentTime;
    time(&currentTime);
    struct tm *localTime = localtime(&currentTime);
    int currentHour = localTime->tm_hour;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 2) ;
    printf("\n\t\t\t\t\tHello ! ");
    if(currentHour >= 5 && currentHour < 12)
        printf("Good Morning");
    else if(currentHour >= 12 && currentHour <= 16)
        printf("Good Afternoon");
    else if(currentHour > 16 && currentHour <= 22)
        printf("Good Evening");
    else
        printf("Good Night");
    printf("\n\t\t\tI am Your Personal Assistant. Good to see you here.\n\n");
    while(1)
    {
        user_input[0]  = 0;//empty for new cmd
        SetConsoleTextAttribute(hConsole, 14) ;
        printf("\nUser: ");
        SetConsoleTextAttribute(hConsole, 7) ;
        gets(user_input);
        SetConsoleTextAttribute(hConsole, 2) ;
        printf("Assistant :");
        SetConsoleTextAttribute(hConsole, 7) ;
        if(strcmp(user_input, "exit")==0 || strcmp(user_input, "bye")==0)
        {
            printf(" Bye \n      See You Soon ");
            break;
        }
        else if(strcmp(user_input,"  ")==0 || strcmp(user_input,"")==0 || strcmp(user_input," ")==0)
        {
            printf(" Please enter something\n");
        }
        else if(strcmp(user_input,"hi")==0 || strcmp(user_input,"hii")==0 || strcmp(user_input,"hey")==0 || strcmp(user_input,"hello")==0 ||  strcmp(user_input,"hyy")==0)
        {

            printf(" Hello I am your Personal Assistant\n      What brought you here today? :)\n");
        }
        else if(strcmp(user_input,"c")==0 || strcmp(user_input,"C")==0)
        {
            printf(" Opening C Directory\n");
            system("start C:\\");
        }
            else if(strcmp(user_input,"close it")==0 || strcmp(user_input,"close c")==0)
        {
            printf(" closing C Directory\n");
            system("taskkill ");
        }
        else if(strcmp(user_input,"d")==0 || strcmp(user_input,"D")==0)
        {
            printf(" Opening D Directory\n");
            system("start D: directory");
        }
        else if(strcmp(user_input,"e")==0 || strcmp(user_input,"E")==0)
        {
            printf(" Opening E Directory\n");
            system("start E: directory");
        }
            else if(strcmp(user_input,"desktop")==0 )
        {
            printf(" Opening E Directory\n");
            system("start C:\\Users\\A\\OneDrive\\Desktop");
        }
    

        else if(strcmp(user_input,"math")==0 || strcmp(user_input,"calculator")==0 || strcmp(user_input,"calc")==0)
        {
            printf(" Opening Calculator\n");
            system("start calc");
        }
    
        else if(strcmp(user_input,"camera\\")==0 || strcmp(user_input,"camera")==0)
        {
            printf(" Opening Camera\n");
            system("start microsoft.windows.camera:");
        }
        else if(strcmp(user_input,"time")==0 || strcmp(user_input, "date")==0)
        {
            time_t t;
            time(&t);
            printf(" It's %s", ctime(&t));
        }
  
        else if(strcmp(user_input,"functions")==0)
        {
            printf("\nCommand                               - Function");
            printf("\nc | C                                 - Open C Directory");
            printf("\nd | D                                 - Open D Directory");
            printf("\ne | E                                 - Open E Directory");
            printf("\nhi | hii | hey | hello|hy             - Wishes Hello");
            printf("\nmath | calculator | calc              - Open Calculator");
            printf("\ncamera | cam                          - Open Camera");
            printf("\ntime | date                           - Current System Time & Date");
        }
        else
        {
           printf("COUlD NOT UNDERSTAND!!\n \tTHE SERVICE WILL BE AVAILABLE SOON !!");
        }
    }
    return 0;
}