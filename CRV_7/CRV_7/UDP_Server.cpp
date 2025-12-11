#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <chrono>
#include <thread>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

void run_udp_server() {
    cout << "\n=== ЗАПУСК UDP СЕРВЕРА ===" << endl;

    // Инициализация WinSock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "Ошибка инициализации Winsock!" << endl;
        return;
    }

    // Создание UDP сокета
    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (serverSocket == INVALID_SOCKET) {
        cerr << "Ошибка создания сокета!" << endl;
        WSACleanup();
        return;
    }

    // Настройка адреса
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(54000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Привязка сокета
    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        cerr << "Ошибка привязки сокета!" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return;
    }

    cout << "UDP сервер запущен на порту 54000" << endl;
    cout << "Ожидание сообщений..." << endl;

    char buffer[1024];
    sockaddr_in clientAddr;
    int clientAddrSize = sizeof(clientAddr);
    bool running = true;
    int messageCount = 0;

    while (running) {
        memset(buffer, 0, sizeof(buffer));

        cout << "\nОжидание сообщения..." << endl;
        int bytesReceived = recvfrom(serverSocket, buffer, sizeof(buffer), 0,
            (sockaddr*)&clientAddr, &clientAddrSize);

        if (bytesReceived == SOCKET_ERROR) continue;

        messageCount++;

        char clientIP[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &clientAddr.sin_addr, clientIP, INET_ADDRSTRLEN);

        cout << "Сообщение #" << messageCount << " от " << clientIP << endl;
        cout << "Текст: " << buffer << endl;

        if (strcmp(buffer, "exit") == 0) {
            cout << "Получена команда выхода" << endl;
            running = false;
        }

        // Отправка ответа
        string response = "UDP сервер получил: ";
        response += buffer;
        sendto(serverSocket, response.c_str(), response.length(), 0,
            (sockaddr*)&clientAddr, clientAddrSize);
    }

    closesocket(serverSocket);
    WSACleanup();
    cout << "UDP сервер завершил работу" << endl;
}