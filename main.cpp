#include <iostream>
#include <fstream>
#include <memory>
#include <chrono>
#include "cli_parser.hpp"
#include "logger.hpp"
#include "prime_utils.hpp"

/**
 * @brief Handles primality testing for a given value using Builder pattern
 * @param value String representation of the number to test
 * @param rounds Number of Miller-Rabin rounds to perform, if the user chose it
 * @param output Output stream for results
 * @return 0 if prime, 1 if composite
 */
int handle_prime_test(const std::string& value, std::optional<int> rounds, std::ostream& output) {
    try {
        auto builder = prime_utils::prime();
        if (rounds.has_value()) builder.rounds(*rounds);
        bool is_prime = builder.test(value);
        
        if (Logger::enabled) {
            Logger::log(Logger::INFO, value, is_prime ? " is prime." : " is not prime.");
        } else {
            output << (is_prime ? "prime" : "composite") << std::endl;
        }
        
        return is_prime ? 0 : 1;
    } catch (const std::invalid_argument& e) {
        throw std::invalid_argument("Invalid number format: " + value);
    }
}

/**
 * @brief Handles prime number generation using Builder pattern
 * @param config Configuration specifying generation parameters
 * @param output Output stream for the generated prime
 * @return 0 on success, 1 on failure
 */
int handle_prime_generation(const Config& config, std::ostream& output) {
    auto start_time = std::chrono::steady_clock::now();
    
    try {
        auto builder = prime_utils::prime().with_stats(Logger::enabled);
        if (config.rounds.has_value()) builder.rounds(*config.rounds);
        
        if (config.digits.has_value()) {
            builder.digits(*config.digits);
            Logger::log(Logger::INFO, "Generating prime with ", *config.digits, " decimal digits.");
        } else {
            builder.bits(*config.bits);
            Logger::log(Logger::INFO, "Generating prime with ", *config.bits, " bits.");
        }
        
        auto stats = builder.generate();
        
        auto end_time = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
            end_time - start_time).count();
        
        if (Logger::enabled) {
            Logger::log(Logger::INFO, "Generated prime: ", stats.value.get_str());
            Logger::log(Logger::INFO, "Generation stats - Attempts: ", stats.attempts, 
                       ", Rejects: ", stats.rejects,
                       ", Miller-Rabin tests: ", (stats.attempts - stats.rejects),
                       ", Time: ", duration, " ms");
        } else {
            output << stats.value << std::endl;
        }
        
        return 0;
    } catch (const std::exception& e) {
        throw std::runtime_error("Prime generation failed: " + std::string(e.what()));
    }
}

/**
 * @brief Main entry point for the prime number generator with Builder pattern
 */
int main(int argc, char* argv[]) {
    try {
        // Parse and validate command-line options
        OptionParser parser;
        Config config = parser.parse(argc, argv);
        
        if (!config.is_valid()) {
            std::cerr << "Error: " << config.validation_error() << std::endl;
            std::cerr << "Use --help for usage information." << std::endl;
            return 1;
        }
        
        if (config.verbose) {
            Logger::enable(Logger::INFO);
        }
        
        // Set up output stream (file or stdout)
        std::unique_ptr<std::ofstream> file_stream;
        std::ostream* output = &std::cout;
        
        if (config.output_file.has_value()) {
            file_stream = std::make_unique<std::ofstream>(*config.output_file);
            if (!*file_stream) {
                std::cerr << "Error: Cannot open output file: " << *config.output_file << std::endl;
                return 1;
            }
            output = file_stream.get();
        }
        
        // Dispatch to appropriate operation handler
        if (config.test_value.has_value()) {
            return handle_prime_test(*config.test_value, config.rounds, *output);
        } else {
            return handle_prime_generation(config, *output);
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Error: Unknown exception occurred" << std::endl;
        return 1;
    }
}
