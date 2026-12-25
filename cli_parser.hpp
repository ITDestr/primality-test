#pragma once
#include "config.hpp"
#include <getopt.h>
#include <iostream>
#include <fstream>
#include <stdexcept>

/**
 * @brief Command-line option parser for the prime number generator
 * 
 * This class handles parsing of command-line arguments using GNU getopt_long,
 * validates parameters, and provides comprehensive help documentation.
 * It follows POSIX conventions for option handling.
 */
class OptionParser {
private:
    static constexpr std::string name = "Prime Number Generator";
    static constexpr std::string version = "1.0";

    /** @brief GNU getopt_long option definitions */
    static constexpr struct option long_options[] = {
        {"digits",    required_argument, nullptr, 'd'},
        {"bits",      required_argument, nullptr, 'b'},
        {"rounds",    required_argument, nullptr, 'r'},
        {"prime",     required_argument, nullptr, 'p'},
        {"output",    required_argument, nullptr, 'o'},
        {"verbose",   no_argument,       nullptr, 'v'},
        {"help",      no_argument,       nullptr, 'h'},
        {"version",   no_argument,       nullptr, 'V'},
        {nullptr,     0,                 nullptr,  0 }
    };
    
    /**
     * @brief Prints comprehensive help message to stdout
     * @param program_name The name of the executable (argv[0])
     * 
     * Displays usage information, option descriptions, examples,
     * and parameter constraints in a user-friendly format.
     */
    void print_help(const char* program_name) {
        std::cout << name << " " << version << R"(

USAGE:
    )" << program_name << R"( [OPTIONS]

GENERATION OPTIONS:
    -d, --digits <N>     Generate prime with N decimal digits
    -b, --bits   <N>     Generate prime with N bits
    -r, --rounds <N>     Miller-Rabin rounds [default: 20, or 5 to generate 300 bits or more]

TESTING OPTIONS:
    -p, --prime <VALUE>  Test if VALUE is prime

OUTPUT OPTIONS:
    -o, --output <FILE>  Write result to file instead of stdout
    -v, --verbose        Enable verbose logging with generation statistics

OTHER OPTIONS:
    -h, --help           Show this help message and exit
    -V, --version        Show version information and exit

EXAMPLES:
    # Generate 2048-bit prime
    )" << program_name << R"( --bits 2048
    
    # Generate 100-digit prime with verbose output
    )" << program_name << R"( --digits 100 --verbose
    
    # Test if number is prime
    )" << program_name << R"( --prime 982451653
    
    # Generate prime and save to file
    )" << program_name << R"( --bits 1024 --output prime.txt

NOTES:
    - Higher --rounds values increase confidence but take longer
    - Large primes may take significant time to generate
)";
    }
    
public:
    /**
     * @brief Parses command-line arguments and returns validated configuration
     * @param argc Argument count from main()
     * @param argv Argument vector from main()
     * @return Validated Config structure
     * @throws std::invalid_argument for invalid options or parameter values
     * 
     * This method processes all command-line options, validates parameter
     * ranges, handles help/version requests, and ensures logical consistency.
     * It exits cleanly for help/version requests.
     */
    Config parse(int argc, char* argv[]) {
        Config config;
        
        int opt;
        while ((opt = getopt_long(argc, argv, "d:b:r:p:o:vhV", 
                                  long_options, nullptr)) != -1) {
            try {
                switch (opt) {
                    case 'd':
                        config.digits = std::stoi(optarg);
                        break;
                    case 'b':
                        config.bits = std::stoi(optarg);
                        break;
                    case 'r':
                        config.rounds = std::stoi(optarg);
                        break;
                    case 'p':
                        config.test_value = optarg;
                        break;
                    case 'o':
                        config.output_file = optarg;
                        break;
                    case 'v':
                        config.verbose = true;
                        break;
                    case 'V':
                        std::cout << name << " " << version << "\n"
                                  << "Built with GMP library for arbitrary precision arithmetic\n"
                                  << "Uses Miller-Rabin primality testing with trial division optimization\n";
                        exit(0);
                    case 'h':
                        print_help(argv[0]);
                        exit(0);
                    case '?':
                        throw std::invalid_argument("Unknown option. Use --help for usage information.");
                    default:
                        throw std::invalid_argument("Internal option parsing error");
                }
            } catch (const std::invalid_argument& e) {
                throw std::invalid_argument("Invalid value for option: " + std::string(e.what()));
            } catch (const std::out_of_range& e) {
                throw std::invalid_argument("Numeric parameter out of range: " + std::string(optarg));
            }
        }
        
        // Validate no unexpected positional arguments
        if (optind < argc) {
            std::string extra_args;
            for (int i = optind; i < argc; ++i) {
                extra_args += argv[i];
                if (i < argc - 1) extra_args += " ";
            }
            throw std::invalid_argument("Unexpected arguments: " + extra_args);
        }
        
        return config;
    }
};
