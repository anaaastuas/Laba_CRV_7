#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

void run_tcp_client() {
    cout << "\n=== ЗАПУСК TCP КЛИЕНТА ===" << endl;

    // Инициализация WinSock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "Ошибка инициализации Winsock!" << endl;
        return;
    }

    // Создание TCP сокета
    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (clientSocket == INVALID_SOCKET) {
        cerr << "Ошибка создания сокета!" << endl;
        WSACleanup();
        return;
    }

    // Настройка адреса сервера
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(55000);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    // Подключение
    if (connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        cerr << "Не удалось подключиться к серверу!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return;
    }

    cout << "Подключено к TCP серверу 127.0.0.1:55000" << endl;
    cout << "Введите сообщения (exit для выхода, stop для остановки сервера):" << endl;

    char buffer[1024];
    char responseBuffer[1024];
    bool running = true;

    while (running) {
        cout << "\nВведите сообщение: ";
        string userInput;
        getline(cin, userInput);

        if (userInput.empty()) continue;

        // Отправка
        send(clientSocket, userInput.c_str(), userInput.length(), 0);

        if (userInput == "exit" || userInput == "stop") {
            running = false;
        }

        // Получение ответа
        int bytesReceived = recv(clientSocket, responseBuffer, sizeof(responseBuffer), 0);
        if (bytesReceived > 0) {
            responseBuffer[bytesReceived] = '\0';
            cout << "Ответ сервера: " << responseBuffer << endl;
        }
    }

    closesocket(clientSocket);
    WSACleanup();
    cout << "TCP клиент завершил работу" << endl;
}