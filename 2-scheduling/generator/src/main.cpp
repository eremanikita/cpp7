#include <iostream>
#include <fstream>
#include "generate.h"

int main() {
    unsigned min_len = 5, max_len = 20;
    for (unsigned proc_num = 2; proc_num <= 20; proc_num += 2) {
        for (unsigned tasks_num = 100; tasks_num <= 2000; tasks_num += 100) {
            std::ofstream out_file("../../input_files" + std::to_string(proc_num) + "_" + std::to_string(tasks_num) + ".csv", std::ios_base::out | std::ios_base::trunc);
            out_file << proc_num << ' ' << tasks_num << "\n";
            auto tasks = generate_tasks(tasks_num, min_len, max_len);
            for (const auto& task_len : tasks) {
                out_file << task_len << "\n";
            }
            out_file.close();
        }
    }
    return 0;
}