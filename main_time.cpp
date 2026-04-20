#include "menu.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <random>

using namespace Menu;

static std::string generateStationName()
{
    static const char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> dist(0, sizeof(chars) - 2);

    std::string name;
    for (int i = 0; i < 15; i++)
    {
        name += chars[dist(gen)];
    }
    return name;
}

static int randomType()
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> dist(1, 3);
    return dist(gen);
}

static int randomNumber(int max)
{
    if (max < 0) return 0;
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, max);
    return dist(gen);
}

static void generateMetro(Metro& metro, int stations_per_line)
{
    for (int line_num = 1; line_num <= 10; line_num++)
    {
        std::string line_name = "Line" + std::to_string(line_num);

        MetroLine* metro_line = new MetroLine(line_name);

        for (int station_num = 1; station_num <= stations_per_line; station_num++)
        {
            std::string station_name = "Station" + std::to_string(line_num) + "_" + std::to_string(station_num);

            SimpleStation* station = nullptr;
            int station_type = randomType();

            switch (station_type)
            {
            case 1:
                station = new SimpleStation(station_name);
                break;
            case 2:
                station = new TransferStation(station_name);
                break;
            case 3:
                station = new Hub(station_name);
                break;
            }

            if (station)
            {
                metro_line->addStation(station);
            }
        }

        metro.addLine(metro_line);
    }

    auto lines = metro.getLines();
    int connections = 0;

    for (int from_line_idx = 0; from_line_idx < lines.size(); from_line_idx++)
    {
        MetroLine* from_line = lines[from_line_idx];
        auto& from_table = from_line->getTableOfStations();

        for (int station_idx = 0; station_idx < (int)from_table.getFilled(); station_idx++)
        {
            auto* from_station = from_table.getElement(station_idx);

            if (!from_station) continue;

            int num_connections = randomNumber(6);

            for (int conn = 0; conn < num_connections; conn++)
            {
                if (from_station->getType() == TRANSFER)
                {
                    auto* ts = dynamic_cast<TransferStation*>(from_station);
                    if (ts)
                    {
                        int target_line_idx;
                        do {
                            target_line_idx = randomNumber(lines.size() - 1);
                        } while (target_line_idx == from_line_idx);

                        MetroLine* target_line = lines[target_line_idx];

                        bool found_same_name = false;
                        for (int target_station_idx = 0; target_station_idx < (int)target_line->getTableOfStations().getFilled(); target_station_idx++)
                        {
                            auto* target_station = target_line->getTableOfStations().getElement(target_station_idx);
                            if (target_station->getName() == from_station->getName() &&
                                target_station->getType() == TRANSFER)
                            {
                                ts->addTransferLine(target_line->getName());

                                auto* target_ts = dynamic_cast<TransferStation*>(target_station);
                                if (target_ts)
                                {
                                    target_ts->addTransferLine(from_line->getName());
                                }

                                connections++;
                                found_same_name = true;
                                break;
                            }
                        }
                    }
                }
                else if (from_station->getType() == HUB)
                {
                    auto* hs = dynamic_cast<Hub*>(from_station);
                    if (hs)
                    {
                        int target_line_idx;
                        do {
                            target_line_idx = randomNumber(lines.size() - 1);
                        } while (target_line_idx == from_line_idx);

                        MetroLine* target_line = lines[target_line_idx];
                        auto& target_table = target_line->getTableOfStations();

                        if (target_table.getFilled() > 0)
                        {
                            int target_station_idx = randomNumber(target_table.getFilled() - 1);
                            auto* target_station = target_table.getElement(target_station_idx);

                            if (target_station && target_station->getType() == HUB)
                            {
                                auto* target_hub = dynamic_cast<Hub*>(target_station);
                                if (target_hub)
                                {
                                    hs->addTransfer(target_station->getName(), target_line->getName());
                                    target_hub->addTransfer(from_station->getName(), from_line->getName());

                                    connections++;
                                }
                            }
                        }
                    }
                }

                if (from_station->getType() == TRANSFER)
                {
                    auto* ts = dynamic_cast<TransferStation*>(from_station);
                    if (ts && ts->getTransferLines().size() >= 3) break;
                }
                else if (from_station->getType() == HUB)
                {
                    auto* hs = dynamic_cast<Hub*>(from_station);
                    if (hs && hs->getTransfers().size() >= 3) break;
                }
            }
        }
    }
}

int main()
{
    int stations_per_line;
    std::cout << "Enter number of stations per line: ";
    std::cin >> stations_per_line;

    if (std::cin.fail() || stations_per_line <= 0)
    {
        std::cout << "Invalid input! Using default: 10 stations per line." << std::endl;
        stations_per_line = 10;
        std::cin.clear();
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    const int test_runs = 5;

    std::cout << "\n=== Multi-threaded Tests ===" << std::endl;
    double total_time_multi = 0.0;

    for (int run = 0; run < test_runs; run++)
    {
        Metro metro;

        std::cout << "\nTest " << run + 1 << "/" << test_runs
            << ": Generating metro..." << std::endl;

        generateMetro(metro, stations_per_line);

        double time = Multithreaded(metro);

        total_time_multi += time;

        std::cout << "Multi-threaded test " << run + 1 << " time: " << time << " ms" << std::endl;
    }

    double average_time_multi = total_time_multi / test_runs;
    std::cout << "\nMulti-threaded average time: " << average_time_multi << " ms" << std::endl;

    std::cout << "\n=== Single-threaded Tests ===" << std::endl;
    double total_time_single = 0.0;

    for (int run = 0; run < test_runs; run++)
    {
        Metro metro;

        std::cout << "\nTest " << run + 1 << "/" << test_runs << ": Generating metro..." << std::endl;

        generateMetro(metro, stations_per_line);

        auto start = std::chrono::high_resolution_clock::now();

        auto lines = metro.getLines();
        for (auto i = lines.begin(); i != lines.end(); i++)
        {
            singleLine(*i, metro);
        }

        auto end = std::chrono::high_resolution_clock::now();

        auto duration = std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(end - start);
        double time = duration.count();

        total_time_single += time;

        std::cout << "Single-threaded test " << run + 1 << " time: " << time << " ms" << std::endl;
    }

    double average_time_single = total_time_single / test_runs;
    std::cout << "\nSingle-threaded average time: " << average_time_single << " ms" << std::endl;

    return 0;
}