#include <iostream>
#include <string>
#include <windows.h>
#include <winhttp.h>

// 1. 콘솔에서 한글이 깨지지 않도록 UTF-8로 맞춥니다.
void SetupKoreanConsole()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

// 2. JSON 문자열 안에서 따옴표 같은 특수 문자를 안전하게 바꿉니다.
std::string EscapeJson(const std::string& text)
{
    std::string result;

    for (char letter : text)
    {
        if (letter == '"')
        {
            result += "\\\"";
        }
        else if (letter == '\\')
        {
            result += "\\\\";
        }
        else if (letter == '\r')
        {
            result += "\\r";
        }
        else if (letter == '\n')
        {
            result += "\\n";
        }
        else
        {
            result += letter;
        }
    }

    return result;
}

// 3. 서버가 보낸 JSON에서 원하는 값을 꺼냅니다.
std::string FindJsonValue(const std::string& json, const std::string& name)
{
    const std::string key = "\"" + name + "\":\"";
    size_t start = json.find(key);

    if (start == std::string::npos)
    {
        return "";
    }

    start += key.length();
    std::string result;

    for (size_t i = start; i < json.length(); ++i)
    {
        char letter = json[i];

        if (letter == '"' && (i == start || json[i - 1] != '\\'))
        {
            break;
        }

        if (letter == '\\' && i + 1 < json.length())
        {
            char next = json[i + 1];

            if (next == 'n')
            {
                result += '\n';
            }
            else if (next == 'r')
            {
                // Windows 줄바꿈의 앞부분이므로 화면에는 따로 출력하지 않습니다.
            }
            else
            {
                result += next;
            }

            ++i;
        }
        else
        {
            result += letter;
        }
    }

    return result;
}

// 4. 로컬 AI 서버의 /chat 주소로 메시지를 보냅니다.
std::string SendMessageToServer(const std::string& message)
{
    const std::wstring serverHost = L"localhost";
    const int serverPort = 8080;
    const std::wstring serverPath = L"/chat";

    std::string requestBody = "{\"message\":\"" + EscapeJson(message) + "\"}";
    std::string responseBody;

    HINTERNET session = WinHttpOpen(
        L"TrpgLocalAiClient/1.0",
        WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
        WINHTTP_NO_PROXY_NAME,
        WINHTTP_NO_PROXY_BYPASS,
        0);

    if (session == nullptr)
    {
        return "서버 요청 준비에 실패했습니다.";
    }

    HINTERNET connection = WinHttpConnect(session, serverHost.c_str(), serverPort, 0);
    if (connection == nullptr)
    {
        WinHttpCloseHandle(session);
        return "로컬 AI 서버에 연결하지 못했습니다. 서버가 켜져 있는지 확인하세요.";
    }

    HINTERNET request = WinHttpOpenRequest(
        connection,
        L"POST",
        serverPath.c_str(),
        nullptr,
        WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES,
        0);

    if (request == nullptr)
    {
        WinHttpCloseHandle(connection);
        WinHttpCloseHandle(session);
        return "서버 요청 만들기에 실패했습니다.";
    }

    // 4-1. 연결은 빠르게 확인하고, AI 답변은 최대 30초까지 기다립니다.
    WinHttpSetTimeouts(request, 3000, 3000, 3000, 30000);

    std::wstring headers = L"Content-Type: application/json\r\n";
    BOOL sent = WinHttpSendRequest(
        request,
        headers.c_str(),
        static_cast<DWORD>(headers.length()),
        reinterpret_cast<LPVOID>(requestBody.data()),
        static_cast<DWORD>(requestBody.size()),
        static_cast<DWORD>(requestBody.size()),
        0);

    if (sent && WinHttpReceiveResponse(request, nullptr))
    {
        DWORD size = 0;

        do
        {
            WinHttpQueryDataAvailable(request, &size);

            if (size == 0)
            {
                break;
            }

            std::string buffer(size, '\0');
            DWORD downloaded = 0;

            if (!WinHttpReadData(request, buffer.data(), size, &downloaded))
            {
                break;
            }

            buffer.resize(downloaded);
            responseBody += buffer;
        } while (size > 0);
    }

    WinHttpCloseHandle(request);
    WinHttpCloseHandle(connection);
    WinHttpCloseHandle(session);

    if (responseBody.empty())
    {
        return "서버 응답을 받지 못했습니다. localhost:8080/chat 서버를 확인하세요.";
    }

    std::string answer = FindJsonValue(responseBody, "answer");

    if (answer.empty())
    {
        return responseBody;
    }

    return answer;
}

int main()
{
    // 5. 프로그램 시작 준비를 합니다.
    SetupKoreanConsole();

    std::cout << "TRPG AI 채팅을 시작합니다.\n";
    std::cout << "종료하려면 exit를 입력하세요.\n\n";

    while (true)
    {
        std::cout << "> ";

        // 6. 사용자가 입력한 문장을 읽습니다.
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

        // 7. 서버에 질문을 보내고 답변을 출력합니다.
        std::string serverAnswer = SendMessageToServer(userMessage);
        std::cout << serverAnswer << "\n\n";
    }

    return 0;
}
