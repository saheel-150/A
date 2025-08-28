#include <stdio.h>
#include <conio.h>  
#include <string.h>
#include <Windows.h>
#include <time.h>

#define ESC 27

char user_input[100];

int main()
{
    time_t currentTime;
    time(&currentTime);
    struct tm *localTime = localtime(&currentTime);
    int currentHour = localTime->tm_hour;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 2);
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
        user_input[0] = 0;
        SetConsoleTextAttribute(hConsole, 14);
        printf("\nUser: ");
        SetConsoleTextAttribute(hConsole, 7);
        gets(user_input);
        SetConsoleTextAttribute(hConsole, 2);
        printf("Assistant: ");
        SetConsoleTextAttribute(hConsole, 7);
        
        if(strcmp(user_input, "exit") == 0 || strcmp(user_input, "bye") == 0)
        {
            printf("Bye \n      See You Soon ");
            break;
        }
        else if(strcmp(user_input, "  ") == 0 || strcmp(user_input, "") == 0 || strcmp(user_input, " ") == 0)
        {
            printf("Please enter something\n");
        }
        else if(strcmp(user_input, "hi") == 0 || strcmp(user_input, "hii") == 0 || strcmp(user_input, "hey") == 0 || strcmp(user_input, "hello") == 0 ||  strcmp(user_input, "hyy") == 0)
        {
            printf("Hello I am your Personal Assistant\n      What brought you here today? :)\n");
        }
        else if(strcmp(user_input, "open c") == 0 || strcmp(user_input, "c") == 0)
        {
            printf("Opening C Directory\n");
            system("start C:\\");
        }
        else if(strcmp(user_input, "close c") == 0)
        {
            printf("We recommend to not terminate the 'C' directory with help of chatbot, It will also terminate the current desktop\n");
        }
        else if(strcmp(user_input, "open d") == 0 || strcmp(user_input, "d") == 0)
        {
            printf("Opening D Directory\n");
            system("start D:\\");
        }
        else if(strcmp(user_input, "close d") == 0)
        {
            printf("Closing D Directory\n");
            system("We recommend to not terminate the 'D' directory with help of chatbot, It will also terminate the current desktop\n");
        }
        else if(strcmp(user_input, "open e") == 0 || strcmp(user_input, "e") == 0)
        {
            printf("Opening E Directory\n");
            system("start E:\\");
        }
        else if(strcmp(user_input, "close e") == 0)
        {
            printf("Closing E Directory\n");
            system("taskkill /IM explorer.exe /F && start explorer.exe");
        }
        else if(strcmp(user_input, "open desktop") == 0)
        {
            printf("Opening Desktop\n");
            system("start C:\\Users\\A\\OneDrive\\Desktop");
        }
        else if(strcmp(user_input, "close desktop") == 0)
        {
            printf("Closing Desktop\n");
            system("taskkill /IM explorer.exe /F && start explorer.exe");
        }
        else if(strcmp(user_input, "open calculator") == 0 || strcmp(user_input, "calculator") == 0 || strcmp(user_input, "calc") == 0)
        {
            printf("Opening Calculator\n");
            system("start calc");
        }
        else if(strcmp(user_input, "close calculator") == 0)
        {
            printf("Closing Calculator\n");
            system("taskkill /IM calculator.exe /F");
        }
        else if(strcmp(user_input, "open camera") == 0 || strcmp(user_input, "camera") == 0)
        {
            printf("Opening Camera\n");
            system("start microsoft.windows.camera:");
        }
        else if(strcmp(user_input, "close camera") == 0)
        {
            printf("Closing Camera\n");
            system("taskkill /IM WindowsCamera.exe /F");
        }
        else if(strcmp(user_input, "time") == 0 || strcmp(user_input, "date") == 0)
        {
            time_t t;
            time(&t);
            printf("It's %s", ctime(&t));
        }
        else if(strcmp(user_input, "functions") == 0)
        {
            printf("\nCommand                               - Function");
            printf("\nopen c | c                            - Open C Directory");
            printf("\nclose c                               - Close C Directory");
            printf("\nopen d | d                            - Open D Directory");
            printf("\nclose d                               - Close D Directory");
            printf("\nopen e | e                            - Open E Directory");
            printf("\nclose e                               - Close E Directory");
            printf("\nopen desktop                          - Open Desktop");
            printf("\nclose desktop                         - Close Desktop");
            printf("\nhi | hii | hey | hello | hy           - Wishes Hello");
            printf("\nopen calculator | calculator | calc   - Open Calculator");
            printf("\nclose calculator                      - Close Calculator");
            printf("\nopen camera | camera                  - Open Camera");
            printf("\nclose camera                          - Close Camera");
            printf("\ntime | date                           - Current System Time & Date");
        }
        else
        {
            printf("COULD NOT UNDERSTAND!!\n \tTHE SERVICE WILL BE AVAILABLE SOON !!");
        }
    }
    return 0;
}