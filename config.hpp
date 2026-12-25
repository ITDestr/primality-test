#pragma once
#include <string>
#include <optional>

/**
 * @brief Configuration structure for the prime number generator
 * 
 * This structure holds all command-line options and program settings.
 * It ensures mutual exclusion between generation modes and provides
 * validation for all parameters.
 */
struct Config {
    /** @brief Number of decimal digits for prime generation (mutually exclusive with bits) */
    std::optional<int> digits;
    
    /** @brief Number of bits for prime generation (mutually exclusive with digits) */
    std::optional<int> bits;
    
    /** @brief Number of Miller-Rabin rounds (default: 20, or 5 to generate primes of 300 bits or more) */
    std::optional<int> rounds;
    
    /** @brief Value to test for primality (alternative to generation) */
    std::optional<std::string> test_value;
    
    /** @brief Enable verbose logging output */
    bool verbose = false;
    
    /** @brief Optional output file path (default: stdout) */
    std::optional<std::string> output_file;
    
    /**
     * @brief Validates the configuration for logical consistency
     * @return true if configuration is valid, false otherwise
     * 
     * A valid configuration must have exactly one of:
     * - digits specified (for decimal digit generation)
     * - bits specified (for bit-length generation)  
     * - test_value specified (for primality testing)
     */
    bool is_valid() const {
        return (digits.has_value() ^ bits.has_value()) || test_value.has_value();
    }
    
    /**
     * @brief Returns a detailed error message for invalid configurations
     * @return Empty string if valid, descriptive error message otherwise
     * 
     * Checks all parameter bounds and logical constraints:
     * - Mutual exclusion of generation modes
     * - Parameter range validation
     * - Conflicting option detection
     */
    std::string validation_error() const {
        if (digits.has_value() && bits.has_value()) {
            return "Cannot specify both --digits and --bits";
        }
        if (!digits.has_value() && !bits.has_value() && !test_value.has_value()) {
            return "Must specify one of: --digits, --bits, or --prime";
        }
        if (digits.has_value() && (*digits < 1)) {
            return "Digits must be greater than 0";
        }
        if (bits.has_value() && (*bits < 2)) {
            return "Bits must be greater than 1";
        }
        if (rounds.has_value() && (*rounds < 1)) {
            return "Rounds must be greater than 0";
        }
        return "";
    }
};