#include "console.hpp"
#include "network.hpp"
#include "utils.hpp"
#include <iostream>
#include <sstream>
#include <ctime>
#include <iomanip>

using namespace std;

class redirect_output_wrapper {
    ostream& stream;
    streambuf* const old_buf;

public:
    redirect_output_wrapper(ostream& src)
        : stream(src), old_buf(src.rdbuf()) {}

    ~redirect_output_wrapper() {
        stream.rdbuf(old_buf);
    }

    void redirect(ostream& dest) {
        stream.rdbuf(dest.rdbuf());
    }
};

void printMenu() {
    cout << "1. Добавить трубу\n"
         << "2. Добавить КС\n"
         << "3. Просмотр всех объектов\n"
         << "4. Редактировать трубу\n"
         << "5. Редактировать КС\n"
         << "6. Сохранить\n"
         << "7. Загрузить\n"
         << "8. Удалить трубу\n"
         << "9. Удалить КС\n"
         << "10. Поиск труб\n"
         << "11. Поиск КС\n"
         << "12. Пакетное редактирование труб\n"
         << "13. Соединить КС с трубой\n"
         << "14. Отключить трубу от сети\n"
         << "15. Топологическая сортировка\n"
         << "16. Кратчайший путь между КС\n"
         << "17. Максимальный поток\n"
         << "0. Выход\n";
}

int runConsole() {
    map<int, Pipe> pipes;
    map<int, CompressStation> stations;
    map<int, Link> links;
    int nextId = 1;

    time_t now = time(nullptr);
    ostringstream name;
    name << "log_" << put_time(localtime(&now), "%d_%m_%Y_%H_%M_%S") << ".txt";
    ofstream logfile(name.str(), ios::app);
    redirect_output_wrapper cerrOut(cerr);
    if (logfile) cerrOut.redirect(logfile);

    while (cin) {
        printMenu();
        cout << "\nВведите команду: ";
        int choice;
        if (!inputInt(choice, 0, 17)) {
            break;
        }

        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1: {
                Pipe pipe(nextId);
                if (!pipe.createPipe()) {
                    break;
                }
                nextId++;
                pipes.emplace(pipe.getId(), pipe);
                cout << "Добавлена труба. ID: " << pipe.getId() << "\n";
                break;
            }

            case 2: {
                CompressStation station(nextId);
                if (!station.createCS()) {
                    break;
                }
                nextId++;
                stations.emplace(station.getId(), station);
                cout << "Добавлена КС. ID: " << station.getId() << "\n";
                break;
            }

            case 3:
                showObjects(pipes, stations, links);
                break;

            case 4: {
                int id = inputId(pipes);
                if (id != 0) {
                    pipes.at(id).editPipe();
                }
                break;
            }

            case 5: {
                int id = inputId(stations);
                if (id != 0) {
                    stations.at(id).editCS();
                }
                break;
            }

            case 6:
                saveFile(pipes, stations, links);
                break;

            case 7:
                loadFile(pipes, stations, links, nextId);
                break;

            case 8: {
                int id = inputId(pipes);
                if (id != 0 && removePipe(pipes, links, id)) {
                    cout << "Труба удалена\n";
                }
                break;
            }

            case 9: {
                int id = inputId(stations);
                if (id != 0 && disconnectStation(links, id)) {
                    stations.erase(id);
                    cout << "КС удалена\n";
                }
                break;
            }

            case 10:
                findPipes(pipes);
                break;

            case 11:
                findCS(stations);
                break;

            case 12:
                editPipes(pipes, links);
                break;

            case 13:
                connect(pipes, stations, links, nextId);
                break;

            case 14:
                disconnect(links);
                break;

            case 15:
                topologicalSort(stations, links);
                break;

            case 16:
                findShortestPath(pipes, stations, links);
                break;

            case 17:
                findMaxFlow(pipes, stations, links);
                break;
        }

    }
    return 0;
}
