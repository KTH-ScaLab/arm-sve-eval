#include <chrono>
#include <complex>
#include <iostream>
#include <random>

#include <cxxopts.hpp>

#include "state.hpp"
extern "C" {
#include "myperf.h"
}
int main(int argc, char *argv[])
{
    cxxopts::Options options("qsim-gate-bench", "Basic gate benchmark");
    
    // clang-format off
    options.add_options()
        ("samples", "# of samples", cxxopts::value<int>()->default_value("1000"))
        ("target", "Target qubit", cxxopts::value<int>()->default_value("0"))
        ("control", "Control qubit", cxxopts::value<int>()->default_value("1"))
        ("depth", "Depth of the circuit", cxxopts::value<int>()->default_value("10"))
        ("qubits", "# of qubits", cxxopts::value<int>()->default_value("10"))
        ("batch-size", "Batch size", cxxopts::value<int>()->default_value("1000"))
        ("trials", "# of trials", cxxopts::value<int>()->default_value("10"))
        ("gate", "Gate to act", cxxopts::value<std::string>()->default_value("RX"))
        ("noise-rate", "Noise rate", cxxopts::value<double>()->default_value("0.1"))
        ("help", "Print usage");
    // clang-format on

    auto result = options.parse(argc, argv);
    int fd[TOTAL_EVENTS];                                                   
    int id[TOTAL_EVENTS]; 
    configure_measure(fd,id);

    int n_samples = result["samples"].as<int>();
    int target = result["target"].as<int>();
    int control = result["control"].as<int>();
    int depth = result["depth"].as<int>();
    int n_qubits = result["qubits"].as<int>();
    int batch_size = result["batch-size"].as<int>();
    int n_trials = result["trials"].as<int>();
    double noise_rate = result["noise-rate"].as<double>();
    std::string gate_name = result["gate"].as<std::string>();

    if (gate_name != "RX" && gate_name != "H" && gate_name != "T" && gate_name != "CNOT" &&
        gate_name != "NOISE") {
        std::cout << "Gate type \"" << gate_name << "\" is unsupported" << std::endl;
        return 0;
    }

    if (result.count("help")) {
        std::cout << options.help() << std::endl;
        return 0;
    }

    std::random_device seed_gen;
    std::mt19937 engine(seed_gen());
    std::uniform_real_distribution<double> dist(0.0, M_PI * 2);
    std::vector<double> durations;
    State state(n_qubits, batch_size);

    // Warmup run
    if (gate_name == "RX") {
        state.act_rx_gate(dist(engine), target);
    } else if (gate_name == "H") {
        state.act_h_gate(target);
    } else if (gate_name == "T") {
        state.act_t_gate(target);
    } else if (gate_name == "CNOT") {
        state.act_cnot_gate(target, control);
    } else if (gate_name == "NOISE") {
        state.act_depolarizing_gate_1q(target, noise_rate);
    }


   start_measure(fd);
    for (int trial = 0; trial < n_trials; trial++) {
        int rand=dist(engine);
   // 	start_measure(fd);
        auto start_time = std::chrono::high_resolution_clock::now();
        for (int batch = 0; batch < n_samples; batch += batch_size) {
            for (int d = 0; d < depth; d++) {
                if (gate_name == "RX") {
                    state.act_rx_gate(rand, target);
                } else if (gate_name == "H") {
                    state.act_h_gate(target);
                } else if (gate_name == "T") {
                    state.act_t_gate(target);
                } else if (gate_name == "CNOT") {
                    state.act_cnot_gate(target, control);
                } else if (gate_name == "NOISE") {
                    state.act_depolarizing_gate_1q(target, noise_rate);
                }
            }
        }

        state.synchronize();
        auto end_time = std::chrono::high_resolution_clock::now();
//	stop_measure(fd);
        auto duration =
            std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
        durations.push_back(duration.count() / 1e6);
    }

    stop_measure(fd);
    double average = 0.0;
    for (int trial = 0; trial < n_trials; trial++) {
        average += durations[trial];
    }
    average /= n_trials;

    double variance = 0.0;
    for (int trial = 0; trial < n_trials; trial++) {
        variance += (durations[trial] - average) * (durations[trial] - average);
    }
    variance = variance / n_trials;

    std::cout << average << std::endl;
    print_results(fd,id);
    close_measure(fd);
    return 0;
}
