#include <Book.h>

int main()
{
    // 1. Задаем даты (конец регистрации и начало конференции в будущем)
    Date regEnd(0, 18, 10, 5, 2027);
    Date confStart(0, 10, 15, 5, 2027);

    // 2. Создаем прайс-лист (тарифы)
    std::map<str, size_t> prices = {
        {"Listener", 0},
        {"Speaker", 200},
        {"VIP", 500}};

    // 3. Создаем конференцию
    Conference conf(confStart, "IT Conf 2027", 10, prices, regEnd);

    // 4. Создаем пользователей
    User u1("Ivan", 20, "ivan@mail.com", 1000);  // Хватит на VIP
    User u2("Olena", 21, "olena@mail.com", 100); // Не хватит на VIP, хватит на Listener
    User u3("Max", 22, "max@mail.com", 300);     // Хватит на Speaker

    // 5. Регистрируем участников
    conf.to_register(u1, "VIP");      // Пройдет (1000 >= 500)
    conf.to_register(u2, "VIP");      // Не пройдет (100 < 500)
    conf.to_register(u2, "Listener"); // Пройдет (бесплатно)
    conf.to_register(u3, "Speaker");  // Пройдет (300 >= 200)

    // 6. Проверяем список зарегистрированных и их ID (коды бейджей)
    std::cout << "Registered users:\n";
    conf.showAll();

    // 7. Проверяем остаток баланса и присвоенный ID у пользователя
    std::cout << "\nIvan balance: " << u1.getBalance() << "$\n";
    std::cout << "Olena balance: " << u2.getBalance() << "$\n";

    return 0;
}
