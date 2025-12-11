#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;

// Прототипы функций из других файлов
void run_udp_server();
void run_udp_client();
void run_tcp_server();
void run_tcp_client();

void setConsoleColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void clearScreen() {
    system("cls");
}

int main() {
    setlocale(LC_ALL, "Russian");

    int choice;

    do {
        clearScreen();
        setConsoleColor(11); // Голубой

        cout << "==========================================" << endl;
        cout << "    ЛАБОРАТОРНАЯ РАБОТА №7: СЕТЬ" << endl;
        cout << "==========================================" << endl;
        cout << endl;

        setConsoleColor(15); // Белый
        cout << "Выберите программу для запуска:" << endl;
        cout << "1. UDP Сервер (порт 54000)" << endl;
        cout << "2. UDP Клиент" << endl;
        cout << "3. TCP Сервер (порт 55000)" << endl;
        cout << "4. TCP Клиент" << endl;
        cout << "5. UDP Сервер + Клиент (автозапуск)" << endl;
        cout << "6. TCP Сервер + Клиент (автозапуск)" << endl;
        cout << "0. Выход" << endl;
        cout << endl;
        cout << "Ваш выбор: ";

        cin >> choice;
        cin.ignore(); // Очистка буфера

        clearScreen();

        switch (choice) {
        case 1:
            run_udp_server();
            break;
        case 2:
            run_udp_client();
            break;
        case 3:
            run_tcp_server();
            break;
        case 4:
            run_tcp_client();
            break;
        case 5:
            cout << "Сначала запустите UDP сервер в одном окне," << endl;
            cout << "а затем UDP клиент в другом окне." << endl;
            break;
        case 6:
            cout << "Сначала запустите TCP сервер в одном окне," << endl;
            cout << "а затем TCP клиент в другом окне." << endl;
            break;
        case 0:
            cout << "Выход из программы..." << endl;
            break;
        default:
            cout << "Неверный выбор!" << endl;
            break;
        }

        if (choice != 0) {
            cout << "\nНажмите любую клавишу для возврата в меню...";
            _getch();
        }

    } while (choice != 0);

    setConsoleColor(7); // Вернуть стандартный цвет
    return 0;
}