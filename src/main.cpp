#include <Book.h>

int main()
{
    // 1. Создаем даты в будущем
    Date regEnd(0, 18, 10, 5, 2027);
    Date confStart(0, 10, 15, 5, 2027);

    // 2. Тарифы
    std::map<str, size_t> prices = {
        {"Listener", 0},
        {"Speaker", 200},
        {"VIP", 500}};

    Conference conf(confStart, "TechConf 2027", 50, prices, regEnd);

    // 3. Пользователи
    User u1("Ivan", 20, "ivan@mail.com", 1000);
    User u2("Olena", 21, "olena@mail.com", 100);

    // 4. Регистрация + Оплата + Подтверждение + Выдача бейджа (внутри to_register)
    conf.to_register(u1, "VIP");      // Спишет 500$, выдаст бейдж
    conf.to_register(u2, "VIP");      // Не хватит денег (100 < 500)
    conf.to_register(u2, "Listener"); // Пройдет бесплатно, выдаст бейдж

    // Получаем коды бейджей участников
    size_t badgeIvan = u1.getUserIDFromConference(conf.getId());
    size_t badgeOlena = u2.getUserIDFromConference(conf.getId());

    std::cout << "\n--- All Registered ---\n";
    conf.showAll();

    // 5. Отметка о посещении (пришел только Ivan, Olena не пришла)
    std::cout << "\n--- Check-In ---\n";
    conf.checkIn(badgeIvan, true);
    conf.checkIn(999999, true); // Проверка несуществующего бейджа

    // 6. Выдача сертификатов
    std::cout << "\n--- Certificates ---\n";
    std::cout << conf.getCertificate(badgeIvan);  // Выдаст сертификат
    std::cout << conf.getCertificate(badgeOlena); // Откажет (не посетила)

    return 0;
}
