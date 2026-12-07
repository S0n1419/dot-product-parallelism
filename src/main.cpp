#include <algorithm>
#include <cmath>
#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <omp.h>
#include <sstream>
#include <string>
#include <vector>

#include "dotprod/dot.hpp"
#include "dotprod/io.hpp"
#include "dotprod/timer.hpp"

int main(int argc, char** argv) {
    const std::string input_path  = argc > 1 ? argv[1] : "examples/input.txt";
    const std::string output_path = argc > 2 ? argv[2] : "result.txt";

    try {
        // [1] Read the input file
        const auto input = dotprod::io::read_input(input_path);
        const auto& a = input.a().values();
        const auto& b = input.b().values();

        // Repeat count: small n needs more repeats for a stable measurement
        const int repeats = input.size() < 10000 ? 50 : 5;

        // [2] Benchmark serial as the baseline for speedup
        double serial_result = 0.0;
        const auto serial_stats = dotprod::timing::benchmark(
            [&] {
                serial_result = dot_serial(a, b);
                dotprod::timing::do_not_optimize(serial_result);
            }, repeats, 1);

        // Summary block: labels left-aligned in a fixed-width column
        const int label_width = 24;
        std::ostringstream report;
        report << std::left
               << std::setw(label_width) << "Input file:"
               << input_path << '\n'
               << std::setw(label_width) << "Vector size (n):"
               << input.size() << '\n'
               << std::setw(label_width) << "Runs per setting:"
               << repeats << '\n'
               << std::setw(label_width) << "Serial dot product:"
               << std::fixed << std::setprecision(6) << serial_result << '\n'
               << std::setw(label_width) << "Serial median time (s):"
               << std::scientific << std::setprecision(3)
               << serial_stats.median << "\n\n";

        // Thread counts: 1, 2, 4, 8, ... up to the maximum number of CPUs
        const int max_threads = omp_get_max_threads();
        std::vector<int> thread_counts;
        for (int t = 1; t <= max_threads; t *= 2) thread_counts.push_back(t);
        if (thread_counts.back() != max_threads)
            thread_counts.push_back(max_threads);

        // Column widths of the results table
        const int w_threads = 12, w_median = 16, w_speedup = 8,
                  w_efficiency = 19, w_result = 14;

        // Draws a horizontal border such as +---------+------+...
        auto print_border = [&] {
            report << std::setfill('-') << '+'
                   << std::setw(w_threads + 2) << "" << '+'
                   << std::setw(w_median + 2) << "" << '+'
                   << std::setw(w_speedup + 2) << "" << '+'
                   << std::setw(w_efficiency + 2) << "" << '+'
                   << std::setw(w_result + 2) << "" << '+'
                   << std::setfill(' ') << '\n';
        };

        // [3] Benchmark parallel for each thread count
        print_border();
        report << std::right
               << "| " << std::setw(w_threads) << "Thread Count"
               << " | " << std::setw(w_median) << "Median Time (s)"
               << " | " << std::setw(w_speedup) << "Speedup"
               << " | " << std::setw(w_efficiency) << "Efficiency (ratio)"
               << " | " << std::setw(w_result) << "Dot Product"
               << " |\n";
        print_border();

        for (int t : thread_counts) {
            omp_set_num_threads(t);

            double parallel_result = 0.0;
            const auto stats = dotprod::timing::benchmark(
                [&] {
                    parallel_result = dot_parallel(a, b);
                    dotprod::timing::do_not_optimize(parallel_result);
                }, repeats, 1);

            // Verify against serial
            const double tol = 1e-9 * std::max(1.0, std::fabs(serial_result));
            if (std::fabs(parallel_result - serial_result) > tol) {
                std::cerr << "\nError: parallel result (threads=" << t
                          << ") differs too much from the serial result\n";
                return 1;
            }

            const double speedup = dotprod::timing::speedup(
                serial_stats.median, stats.median);
            const double efficiency = dotprod::timing::efficiency(
                serial_stats.median, stats.median, t);

            report << std::right
                   << "| " << std::setw(w_threads) << t
                   << " | " << std::setw(w_median)
                   << std::scientific << std::setprecision(3) << stats.median
                   << " | " << std::setw(w_speedup)
                   << std::fixed << std::setprecision(2) << speedup
                   << " | " << std::setw(w_efficiency) << efficiency
                   << " | " << std::setw(w_result)
                   << std::setprecision(6) << parallel_result
                   << " |\n";
        }
        print_border();

        const std::string report_text = report.str();
        std::ofstream report_file(output_path);
        if (!report_file) {
            throw std::runtime_error("Unable to open report file: " + output_path);
        }
        report_file << report_text;
        if (!report_file) {
            throw std::runtime_error("Failed to write report file: " + output_path);
        }

        std::cout << report_text << "\nReport saved to " << output_path << '\n';
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}