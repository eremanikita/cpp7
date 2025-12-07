#include <cstdlib>
#include <iostream>
#include <fstream>
#include <chrono>
#include <memory>
#include <ostream>
#include <system_error>
#include <tuple>
#include <vector>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <cstring>
#include <sys/wait.h>
#include "classes.h"
#include "generate.h"

const char* SOCKET_PATH = "/tmp/solution_socket";

std::tuple<unsigned, std::vector<unsigned>> read_csv(const std::string& filename) {
    std::ifstream file(filename);
    std::vector<unsigned> res;
    unsigned proc_num, works_num;
    file >> proc_num >> works_num;
    res.reserve(works_num);
    for (int i = 0; i < works_num; ++i) {
        unsigned len;
        file >> len;
        res.push_back(len);
    }
    return std::make_tuple(proc_num, res);
}


void worker_process(int sock_fd, Solution* start_sol, int mutator_strength) {
    Mutator mutator(mutator_strength);
    BoltzmannTemperatureDecrease temp_decr;

    auto best_sol = MainCycle(start_sol, 1000000000000, &mutator, &temp_decr).process();
    unsigned result_score = best_sol->score();
    delete best_sol;

    send(sock_fd, &result_score, sizeof(result_score), 0);
    close(sock_fd);
}

int main() {
    unsigned num_proc;
    std::vector<unsigned> works;
    tie(num_proc, works) = read_csv("../../input_files/out20_2000.csv");

    Solution* init_solution = new Solution(num_proc, works);

    int sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("socket");
        return 1;
    }

    sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    unlink(SOCKET_PATH);
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    if (bind(sock_fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }

    if (listen(sock_fd, num_proc) < 0) {
        perror("listen");
        return 1;
    }

    std::ofstream result_log;
    result_log.open("../results.log", std::ios::app);

    ISolution* global_best = init_solution->clone();
    int global_steps_without_improvement = 0;
    auto start_time = std::chrono::high_resolution_clock::now();

    std::vector<pid_t> child_pids;
    for (unsigned i = 0; i < Nproc; ++i) {
        int pid = fork();
        if (pid == 0) {
            int client_sock = socket(AF_UNIX, SOCK_STREAM, 0);
            if (client_sock < 0) {
                perror("socket");
                exit(1);
            }
            while (connect(client_sock, (sockaddr*)&addr, sizeof(addr)) < 0) {}
            proceed_parallel(client_sock, init_solution, 3);
            exit(0);
        } else {
            child_pids.push_back(pid);
        }
    }

    fd_set read_fds;
    std::vector<int> client_fds;

    while (global_steps_without_improvement < 100) {
        int new_client = accept(sock_fd, nullptr, nullptr);
        if (new_client >= 0) {
            client_fds.push_back(new_client);
        }

        FD_ZERO(&read_fds);
        int max_fd = 0;
        for (int fd : client_fds) {
            FD_SET(fd, &read_fds);
            if (fd > max_fd) max_fd = fd;
        }

        timeval timeout{0, 100000};
        int activity = select(max_fd + 1, &read_fds, nullptr, nullptr, &timeout);

        if (activity > 0) {
            for (auto it = client_fds.begin(); it != client_fds.end(); ) {
                int client_fd = *it;
                if (FD_ISSET(client_fd, &read_fds)) {
                    ISolution* received_sol = receive_solution(client_fd);
                    if (received_sol) {
                        if (received_sol->score() < global_best->score()) {
                            delete global_best;
                            global_best = received_sol->clone();
                            global_steps_without_improvement = 0;

                            for (int fd : client_fds) {
                                send_solution(fd, global_best);
                            }
                        } else {
                            global_steps_without_improvement++;
                        }
                        delete received_sol;
                    } else {
                        close(client_fd);
                        it = client_fds.erase(it);
                        continue;
                    }
                }
                ++it;
            }
        } else {
            global_steps_without_improvement++;
        }
    }

    for (int fd : client_fds) {
        send_terminate_signal(fd);
        close(fd);
    }

    for (pid_t pid : child_pids) {
        waitpid(pid, nullptr, 0);
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    result_log << global_best->score() << " " << duration.count() << std::endl;

    delete global_best;
    delete init_solution;
    close(sock_fd);
    return 0;
}
