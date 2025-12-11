#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <chrono>
#include <thread>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

void run_tcp_server() {
    cout << "\n=== ЗАПУСК TCP СЕРВЕРА ===" << endl;

    // Инициализация WinSock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "Ошибка инициализации Winsock!" << endl;
        return;
    }

    // Создание TCP сокета
    SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSocket == INVALID_SOCKET) {
        cerr << "Ошибка создания сокета!" << endl;
        WSACleanup();
        return;
    }

    // Настройка адреса
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(55000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Привязка и прослушивание
    bind(listenSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(listenSocket, SOMAXCONN);

    cout << "TCP сервер запущен на порту 55000" << endl;
    cout << "Ожидание подключений..." << endl;

    sockaddr_in clientAddr;
    int clientAddrSize = sizeof(clientAddr);
    SOCKET clientSocket = accept(listenSocket, (sockaddr*)&clientAddr, &clientAddrSize);

    char clientIP[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &clientAddr.sin_addr, clientIP, INET_ADDRSTRLEN);
    cout << "Клиент подключен: " << clientIP << endl;

    char buffer[1024];
    bool running = true;

    while (running) {
        memset(buffer, 0, sizeof(buffer));

        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytesReceived <= 0) break;

        cout << "Получено: " << buffer << endl;

        if (strcmp(buffer, "stop") == 0) {
            cout << "Команда остановки сервера" << endl;
            running = false;
        }

        // Отправка ответа
        string response = "TCP сервер получил: ";
        response += buffer;
        send(clientSocket, response.c_str(), response.length(), 0);
    }

    closesocket(clientSocket);
    closesocket(listenSocket);
    WSACleanup();
    cout << "TCP сервер завершил работу" << endl;
}