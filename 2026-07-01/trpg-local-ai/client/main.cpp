#include <iostream>
#include <string>
#include <windows.h>

// 콘솔에서 한글이 깨지지 않도록 UTF-8로 맞춥니다.
void SetupKoreanConsole()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

// 나중에 이 함수 안에서 로컬 AI 서버로 메시지를 보낼 예정입니다.
std::string SendMessageToServer(const std::string& message)
{
    return "[서버로 보낼 메시지] " + message;
}

int main()
{
    SetupKoreanConsole();

    std::cout << "TRPG AI 채팅을 시작합니다.\n";
    std::cout << "종료하려면 exit를 입력하세요.\n\n";

    while (true)
    {
        std::cout << "> ";

        std::string userMessage;
        std::getline(std::cin, userMessage);

        // 빈 글을 입력하면 다시 입력받습니다.
        if (userMessage.empty())
        {
            std::cout << "메시지를 입력해 주세요.\n";
            continue;
        }

        // exit를 입력하면 프로그램을 끝냅니다.
        if (userMessage == "exit")
        {
            std::cout << "채팅을 종료합니다.\n";
            break;
        }

        std::string serverAnswer = SendMessageToServer(userMessage);
        std::cout << serverAnswer << "\n\n";
    }

    return 0;
}
