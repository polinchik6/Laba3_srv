#include <iostream>
#include <thread>
#include <mutex>
#include <string>

using namespace std;

// Общие переменные
int coins = 101;
int Bob_coins = 0;
int Tom_coins = 0;
mutex mtx;
bool initial_odd = (coins % 2 == 1); 

// Функция дележа монет
void coin_sharing(string name, int& thief_coins, int& companion_coins) {
    while (true) {
        mtx.lock();

        // Определяем минимальное количество монет, которое должно остаться в мешке
        int min_coins = initial_odd ? 1 : 0;

        // Проверяем условия для взятия монеты:
        if (coins > min_coins && thief_coins <= companion_coins) {
            coins--;
            thief_coins++;

            cout << name << ": " << thief_coins << ", компаньон: " << companion_coins
                << ", осталось: " << coins << endl;
        }

        mtx.unlock();

        if (coins <= min_coins) {
            break;
        }

        this_thread::sleep_for(chrono::milliseconds(10));
    }
}

int main() {
    setlocale(0, "RU");

    initial_odd = (coins % 2 == 1);

    cout << "Начало дележа монет!" << endl;
    cout << "Всего монет: " << coins << " (" << (initial_odd ? "нечетное" : "четное") << " количество)" << endl;

    thread bob_thread(coin_sharing, "Боб", ref(Bob_coins), ref(Tom_coins));
    thread tom_thread(coin_sharing, "Том", ref(Tom_coins), ref(Bob_coins));

    bob_thread.join();
    tom_thread.join();

    cout << "\nФинальный результат:" << endl;
    cout << "У Боба: " << Bob_coins << " монет" << endl;
    cout << "У Тома: " << Tom_coins << " монет" << endl;
    cout << "Осталось в мешке: " << coins << " монет" << endl;

    int total = Bob_coins + Tom_coins + coins;
    cout << "Общая сумма: " << total << " монет" << endl;

    if (coins == 1) {
        cout << "Последняя монета досталась покойнику!" << endl;
    }
    else {
        cout << "Покойнику не досталось монет!" << endl;
    }

    return 0;
}