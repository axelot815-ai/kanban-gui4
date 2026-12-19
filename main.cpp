#include <filesystem>
#include "znachtabl.hpp"
#include <iostream>
#include <sstream>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>

using namespace ftxui;

Element kolona(Status s, const znachTabl& d, std::string zagolofoc) {
    Elements karty;
    karty.push_back(text(zagolofoc) | border);

    for (const Tablica& t : d.zadachi()) {
        if (t.stat == s) {
            karty.push_back(vbox({
                text("#" + std::to_string(t.id) + " " + t.nam),
                text("@" + t.razrab)
            }) | border);
        }
    }
    return vbox(karty) | border | flex;
}

void otrisovka(const znachTabl& d) {
    std::string name;
    for (const auto& razrab : d.razrabotchiki()) {
        if (!name.empty()) name += " ";
        name += razrab;
    }
    auto doc = vbox({
        text(name) | hcenter | border,
        hbox({
            kolona(Status::Backlog, d, "Backlog"),
            kolona(Status::Assigned, d, "Assigned"),
            kolona(Status::InProgress, d, "InProgress"),
            kolona(Status::Blocked, d, "Blocked"),
            kolona(Status::Done, d, "Done")
        })
    });

    auto screen = Screen::Create(Dimension::Full(), Dimension::Fit(doc));
    Render(screen, doc);
    std::cout << screen.ToString() << '\n';
}

bool pustayaStroka(const std::string& text) {
    for (int i = 0; i < text.size(); i++) {
        if (text[i] != ' ' && text[i] != '\t') {
            return false;
        }
    }

    return true;
}

void izmenitStatus(znachTabl& d, int id) {
    std::string status;
    std::cout << "1 - Assigned, 2 - InProgress, 3 - Blocked, 4 - Done\nНовый статус: ";
    if (!std::getline(std::cin, status)) return;

    if (status == "1") {
        d.naznStat(id, Status::Assigned);
    }else if (status == "2"){
         d.naznStat(id, Status::InProgress);
    }else if (status == "3"){ 
        d.naznStat(id, Status::Blocked);
    }else if (status == "4"){
         d.naznStat(id, Status::Done);
    }else{
         std::cout << "Введите число от 1 до 4.\n";
        }
}

void vvod(znachTabl& d) {
    std::string komanda, imya, nazvanie, stroka;

    while (true) {
        otrisovka(d);
        std::cout << "1 - Добавить разработчика\n"
                  << "2 - Добавить задачу\n"
                  << "3 - Назначить исполнителя\n"
                  << "4 - Изменить статус\n"
                  << "0 - Сохранить и выйти\nКоманда: ";

        if (!std::getline(std::cin, komanda) || komanda == "0") break;

        if (komanda == "1") {
            std::cout << "Имя разработчика: ";
            if (!std::getline(std::cin, imya)) break;

            if (pustayaStroka(imya))
                std::cout << "Введите непустое имя.\n";
            else if (ectRazrab(d.razrabotchiki(), imya))
                std::cout << "Такой разработчик уже есть.\n";
            else
                d.adRazrab(imya);
            continue;
        }

        if (komanda != "2" && komanda != "3" && komanda != "4") {
            std::cout << "Неверная команда.\n";
            continue;
        }

        std::cout << "ID задачи: ";
        if (!std::getline(std::cin, stroka)) break;

        std::istringstream vvodId(stroka);
        int id;
        char lishniy;
        vvodId >> id;
        if (!vvodId || id < 0 || (vvodId >> lishniy)) {
            std::cout << "Неверный ID.\n";
            continue;
        }

        int index = nuznElenment(d.zadachi(), id);
        if (komanda == "2") {
            if (id == 0 || index >= 0) {
                std::cout << "Нужен свободный ID больше нуля.\n";
                continue;
            }

            std::cout << "Название задачи: ";
            if (!std::getline(std::cin, nazvanie)) break;
            if (pustayaStroka(nazvanie)) {
                std::cout << "Введите непустое название.\n";
                continue;
            }
        } else {
            if (index < 0 || d.zadachi()[index].stat == Status::Done) {
                std::cout << "Задача не найдена или уже завершена.\n";
                continue;
            }
            if (komanda == "4") {
                izmenitStatus(d, id);
                if (!std::cin) break;
                continue;
            }
        }

        std::cout << "Исполнитель: ";
        if (!std::getline(std::cin, imya)) break;

        if (!ectRazrab(d.razrabotchiki(), imya))
            std::cout << "Сначала добавьте разработчика командой 1.\n";
        else if (komanda == "2")
            d.adElement(id, nazvanie, imya, Status::Backlog);
        else
            d.naznZadach(id, imya);
    }
}

int main() {
    znachTabl d;
    std::error_code error;
    bool exists = std::filesystem::exists("doska.txt", error);

    if (error || (exists && !d.zagruzit())) {
        std::cerr << "Не удалось загрузить doska.txt. Проверьте файл.\n";
        return 1;
    }

    // Заполняем доску примерами только при первом запуске.
    if (!exists) {
        d.adRazrab("Anton");
        d.adRazrab("Bob");
        d.adElement(1, "Login page", "Bob", Status::Assigned);
        d.adElement(2, "DB schema", "Bob", Status::Assigned);
        d.adElement(3, "REST API", "Bob", Status::Assigned);
    }

    vvod(d);
    if (!d.sohranit()) {
        std::cerr << "Не удалось сохранить доску в doska.txt.\n";
        return 1;
    }
    return 0;
}
