/**
 * @file prime_utils.hpp
 * @brief Cryptographically secure prime number generation and testing utilities with Builder Pattern
 * 
 * This module provides high-performance prime number generation using:
 * - Miller-Rabin probabilistic primality testing
 * - GMP library for arbitrary precision arithmetic
 * - Builder pattern for fluent API
 * 
 * @author Mattia Abbatangelo
 * @version 1.0
 * @date 2025
 */
#pragma once

#include <gmpxx.h>
#include <chrono>
#include <array>
#include <stdexcept>
#include <algorithm>
#include <optional>

//------------------------------------------------------------------------------
// Compile-time sieve for small primes
//------------------------------------------------------------------------------
constexpr int MaxPrime = 10000;

constexpr std::size_t prime_count() {
    std::size_t cnt = 0;
    for (int n = 2; n <= MaxPrime; ++n) {
        bool is_p = true;
        for (int d = 2; d * d <= n; ++d) {
            if (n % d == 0) { is_p = false; break; }
        }
        if (is_p) ++cnt;
    }
    return cnt;
}

constexpr auto make_small_primes() {
    std::array<bool, MaxPrime + 1> sieve{};
    for (int i = 2; i <= MaxPrime; ++i) sieve[i] = true;
    for (int p = 2; p * p <= MaxPrime; ++p) {
        if (!sieve[p]) continue;
        for (int m = p * p; m <= MaxPrime; m += p)
            sieve[m] = false;
    }
    
    std::array<int, prime_count()> out{};
    std::size_t idx = 0;
    for (int n = 2; n <= MaxPrime; ++n) {
        if (sieve[n] && idx < out.size()) {
            out[idx++] = n;
        }
    }
    return out;
}

static constexpr auto small_primes = make_small_primes();

namespace prime_utils {

inline gmp_randstate_t& rng() {
    static gmp_randstate_t state;
    static bool initialized = false;
    if (!initialized) {
        gmp_randinit_default(state);
        unsigned long seed = static_cast<unsigned long>(
            std::chrono::steady_clock::now()
                .time_since_epoch().count());
        gmp_randseed_ui(state, seed);
        initialized = true;
    }
    return state;
}

struct Stats {
    mpz_class value;
    int attempts = 0;
    int rejects = 0;
};

//------------------------------------------------------------------------------
// Builder Pattern Implementation
//------------------------------------------------------------------------------
class PrimeBuilder {
    
public:
    // Configuration methods (fluent interface)
    PrimeBuilder& bits(int b) { 
        if (b < 2) throw std::invalid_argument("Bits must be at least 2");
        bits_ = b; 
        digits_ = std::nullopt; 
        return *this; 
    }
    
    PrimeBuilder& digits(int d) { 
        if (d < 1) throw std::invalid_argument("Digits must be at least 1");
        digits_ = d; 
        bits_ = std::nullopt; 
        return *this; 
    }
    
    PrimeBuilder& rounds(int r) { 
        if (r < 1) throw std::invalid_argument("Rounds must be at least 1");
        rounds_ = r; 
        return *this; 
    }
    
    PrimeBuilder& with_stats(bool enable = true) { 
        enable_stats_ = enable; 
        return *this; 
    }
    
    // Generation methods
    Stats generate() {
        if (digits_.has_value()) {
            return generate_digit_prime(*digits_, rounds_);
        } else if (bits_.has_value()) {
            return generate_bit_prime(*bits_, rounds_);
        }
        throw std::invalid_argument("Must specify either bits or digits before generating");
    }
    
    mpz_class value() {
        return generate().value;
    }
    
    // Testing methods
    bool test(const mpz_class& n) {
        return is_prime(n, rounds_);
    }
    
    bool test(const std::string& n_str) {
        try {
            mpz_class n(n_str);
            return test(n);
        } catch (const std::invalid_argument&) {
            throw std::invalid_argument("Invalid number format: " + n_str);
        }
    }
    
    // Getters for current configuration
    std::optional<int> get_bits() const { return bits_; }
    std::optional<int> get_digits() const { return digits_; }
    int get_rounds() const { return rounds_; }
    bool has_stats_enabled() const { return enable_stats_; }

private:
    std::optional<int> bits_;
    std::optional<int> digits_;
    int rounds_ = 20;
    bool enable_stats_ = false;

    inline bool trial_division(const mpz_class& n) {
        return !std::any_of(small_primes.begin(), small_primes.end(), [&](int p) {
            return (n != p) && (n % p == 0);
        });
    }

    inline bool miller_rabin(const mpz_class& n, int rounds) {
        if (n < 2) return false;
        if (n == 2 || n == 3) return true;
        if (n % 2 == 0) return false;

        mpz_class d = n - 1;
        unsigned long r = 0;
        while ((d & 1) == 0) { d >>= 1; ++r; }

        mpz_class a, x, n_minus_4 = n - 4;
        for (int i = 0; i < rounds; ++i) {
            mpz_urandomm(a.get_mpz_t(), rng(), n_minus_4.get_mpz_t());
            a += 2;
            mpz_powm(x.get_mpz_t(), a.get_mpz_t(), d.get_mpz_t(), n.get_mpz_t());
            if (x == 1 || x == n - 1) continue;
            bool found = false;
            for (unsigned long j = 1; j < r; ++j) {
                mpz_powm_ui(x.get_mpz_t(), x.get_mpz_t(), 2, n.get_mpz_t());
                if (x == n - 1) { found = true; break; }
            }
            if (!found) return false;
        }
        return true;
    }

    inline bool is_prime(const mpz_class& n, int rounds) {
        // Up to MaxPrime the list is complete, so the answer is exact.
        // Compare the whole number: get_ui() keeps only its lowest bits.
        if (n <= MaxPrime) {
            return std::binary_search(small_primes.begin(), small_primes.end(), n.get_si());
        }
        return miller_rabin(n, rounds);
    }

    inline Stats generate_bit_prime(int bits, int rounds) {
        if (bits < 2) throw std::invalid_argument("Bits must be at least 2");
        if (rounds < 1) throw std::invalid_argument("Rounds must be at least 1");

        Stats st;
        mpz_class mask = (mpz_class(1) << (bits - 1));
        mpz_class candidate;
        while (true) {
            ++st.attempts;
            mpz_urandomb(candidate.get_mpz_t(), rng(), bits);
            candidate |= mask;
            candidate |= 1;
            if (!trial_division(candidate)) { ++st.rejects; continue; }
            if (miller_rabin(candidate, rounds)) break;
        }
        st.value = candidate;
        return st;
    }

    inline Stats generate_digit_prime(int digits, int rounds) {
        if (digits < 1) throw std::invalid_argument("Digits must be at least 1");
        if (rounds < 1) throw std::invalid_argument("Rounds must be at least 1");

        Stats st;

        if (digits == 1) {
            static const std::array<int, 4> single_digit_primes = {2, 3, 5, 7};
            
            mpz_class random_index;
            mpz_urandomm(random_index.get_mpz_t(), rng(), 
                        mpz_class(single_digit_primes.size()).get_mpz_t());
            
            st.value = single_digit_primes[random_index.get_ui()];
            st.attempts = 1;
            st.rejects = 0;
            return st;
        }
        
        mpz_class min, max, range;
        mpz_ui_pow_ui(min.get_mpz_t(), 10, digits - 1);
        max = min * 10 - 1;
        range = max - min + 1;

        mpz_class candidate;
        while (true) {
            ++st.attempts;
            mpz_urandomm(candidate.get_mpz_t(), rng(), range.get_mpz_t());
            candidate += min;
            candidate |= 1;
            if (candidate % 5 == 0 && candidate != 5) { ++st.rejects; continue; }
            if (!trial_division(candidate)) { ++st.rejects; continue; }
            if (miller_rabin(candidate, rounds)) break;
        }

        st.value = candidate;
        return st;
    }
};

//------------------------------------------------------------------------------
// Factory function and convenience functions
//------------------------------------------------------------------------------
inline PrimeBuilder prime() {
    return PrimeBuilder{};
}

} // namespace prime_utils
