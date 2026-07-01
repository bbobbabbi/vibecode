#include <iostream>
#include <string>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <windows.h>
#include "httplib.h"

const std::string PRIMARY_MODEL = "trpg";
const std::string FALLBACK_MODEL = "llama3.2:3b";

// 1. 콘솔에서 한글이 깨지지 않도록 UTF-8로 맞춥니다.
void SetupKoreanConsole()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

// 2. JSON 문자열에 들어갈 수 있게 특수 문자를 바꿉니다.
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

// 3. 간단한 JSON 값만 꺼냅니다. 예: {"message":"안녕"}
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

// 4. Ollama에게 보낼 질문 문장을 만듭니다.
std::string MakePrompt(const std::string& message)
{
    return message;
}

// 5. 답변이 너무 길면 20줄까지만 남깁니다.
std::string LimitToTwentyLines(const std::string& text)
{
    std::string result;
    int lineCount = 1;

    for (char letter : text)
    {
        if (letter == '\n')
        {
            ++lineCount;

            if (lineCount > 20)
            {
                break;
            }
        }

        result += letter;
    }

    return result;
}

// 6. Ollama 오류가 "모델 없음"인지 확인합니다.
bool IsModelMissing(const httplib::Result& response)
{
    if (!response)
    {
        return false;
    }

    return response->status == 404 || response->body.find("not found") != std::string::npos;
}

// 7. 지정한 모델 하나로 Ollama API에 질문합니다.
httplib::Result AskOllamaModel(httplib::Client& ollama, const std::string& model, const std::string& prompt)
{
    std::string body =
        "{\"model\":\"" + model +
        "\",\"prompt\":\"" + EscapeJson(prompt) +
        "\",\"stream\":false}";

    return ollama.Post("/api/generate", body, "application/json");
}

// 8. 먼저 trpg 모델을 쓰고, 없으면 llama3.2:3b로 다시 시도합니다.
std::string AskOllama(const std::string& message)
{
    httplib::Client ollama("localhost", 11434);
    ollama.set_connection_timeout(3);
    ollama.set_read_timeout(20);
    ollama.set_write_timeout(3);

    std::string prompt = MakePrompt(message);
    auto response = AskOllamaModel(ollama, PRIMARY_MODEL, prompt);

    if (IsModelMissing(response))
    {
        std::cout << PRIMARY_MODEL << " 모델이 없어 " << FALLBACK_MODEL << " 모델로 다시 요청합니다.\n";
        response = AskOllamaModel(ollama, FALLBACK_MODEL, prompt);
    }

    if (!response)
    {
        return "Ollama 서버에 연결하지 못했습니다.";
    }

    if (response->status != 200)
    {
        return "Ollama 서버가 오류를 보냈습니다.";
    }

    std::string answer = FindJsonValue(response->body, "response");

    if (answer.empty())
    {
        return "Ollama 답변을 읽지 못했습니다.";
    }

    return LimitToTwentyLines(answer);
}

int main()
{
    // 9. 서버를 시작할 준비를 합니다.
    SetupKoreanConsole();

    httplib::Server server;

    server.Post("/chat", [](const httplib::Request& request, httplib::Response& response)
    {
        // 10. 클라이언트가 보낸 message 값을 꺼냅니다.
        std::string message = FindJsonValue(request.body, "message");

        if (message.empty())
        {
            response.status = 400;
            response.set_content("{\"answer\":\"message 값이 비어 있습니다.\"}", "application/json; charset=utf-8");
            return;
        }

        // 11. Ollama에 질문하고 클라이언트에게 답변을 돌려줍니다.
        std::cout << "사용자 질문: " << message << "\n";

        std::string answer = AskOllama(message);
        std::string body = "{\"answer\":\"" + EscapeJson(answer) + "\"}";

        response.set_content(body, "application/json; charset=utf-8");
    });

    std::cout << "로컬 AI 서버를 시작합니다.\n";
    std::cout << "주소: http://localhost:8080/chat\n";
    std::cout << "종료하려면 이 창에서 Ctrl + C를 누르세요.\n\n";

    server.listen("localhost", 8080);

    return 0;
}
