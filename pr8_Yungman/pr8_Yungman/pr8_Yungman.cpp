// pr8_Yungman.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>

volatile int n=0;
const int trassa = 50;
volatile int mesto = 0;
volatile bool finish = false;
int countturtles = 0;

DWORD WINAPI Turtles(LPVOID iNum)
{
    int nomer = (int)iNum;
    std::cout << "Черепаха" << nomer << "начала старт"<< std::endl;
    while (n < trassa)
    {
        int hod = rand() % 3;
        n += hod;
        //Sleep(rand() % 3000 + 1000);
        if (n > trassa) n = trassa;
        {
            std::cout << "Черепаха" << nomer << "на позиции" << nomer<<std::endl;
        }
        if (hod >= trassa)
        {
            mesto = 1;
            finish = true;
        }
    }
    
    std::cout << "Черепаха" << nomer << "пришла на финиш" << std::endl;
    return 0;
}

int main()
{
    setlocale(0, "rus");
    std::cout << "Введите колличество черепах" << std::endl;
    std::cin >> countturtles;

    while (true)
    {
        //system("cls");
        for (int i = 0; i < trassa; i++)
        {
            if (i == 0 || i == 49)
            {
                std::cout << "1 ";
            }

            else
            {
                std::cout << ". ";
            }

        }
        std::cout << std::endl;
        int inc = countturtles;
        HANDLE* hThread= new HANDLE[countturtles];
        DWORD IDThread;
        
        for (int i = 0; i < countturtles; i++)
        {
            hThread[i] = CreateThread(NULL, 0, Turtles, (void*)inc, 0, &IDThread);
        }
        if (hThread == NULL)
            return GetLastError();
        delete[] hThread;

        WaitForSingleObject(hThread, INFINITE);

    }

    std::cout << "Гонка завершена " << n << std::endl;
    std::cout << "Победила черепаха , номер -  " << n << std::endl;

    return 0;

}
