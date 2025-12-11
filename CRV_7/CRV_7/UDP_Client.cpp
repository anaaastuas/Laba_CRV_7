#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

void run_udp_client() {
    cout << "\n=== ЗАПУСК UDP КЛИЕНТА ===" << endl;

    // Инициализация WinSock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "Ошибка инициализации Winsock!" << endl;
        return;
    }

    // Создание UDP сокета
    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (clientSocket == INVALID_SOCKET) {
        cerr << "Ошибка создания сокета!" << endl;
        WSACleanup();
        return;
    }

    // Настройка адреса сервера
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(54000);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    cout << "Подключение к серверу 127.0.0.1:54000" << endl;
    cout << "Введите сообщения (exit для выхода):" << endl;

    char buffer[1024];
    char responseBuffer[1024];
    bool running = true;

    while (running) {
        cout << "\nВведите сообщение: ";
        string userInput;
        getline(cin, userInput);

        if (userInput.empty()) continue;

        // Отправка
        sendto(clientSocket, userInput.c_str(), userInput.length(), 0,
            (sockaddr*)&serverAddr, sizeof(serverAddr));

        if (userInput == "exit") {
            running = false;
            continue;
        }

        // Получение ответа
        sockaddr_in fromAddr;
        int fromAddrSize = sizeof(fromAddr);
        int bytesReceived = recvfrom(clientSocket, responseBuffer, sizeof(responseBuffer), 0,
            (sockaddr*)&fromAddr, &fromAddrSize);

        if (bytesReceived > 0) {
            responseBuffer[bytesReceived] = '\0';
            cout << "Ответ сервера: " << responseBuffer << endl;
        }
    }

    closesocket(clientSocket);
    WSACleanup();
    cout << "UDP клиент завершил работу" << endl;
}