# Prime Number Generator
A prime number generator and primality testing tool built in C++. This application uses the Miller-Rabin probabilistic primality test with GMP library for arbitrary precision arithmetic, making it suitable for generating large primes generally used in cryptographic applications.

## Features
**Prime Generation:** Generate primes with specific bit lengths or decimal digits \
**Primality Testing:** Test whether a given number is prime using Miller-Rabin algorithm \
**Statistics:** Optional verbose mode with generation statistics and timing \
**Flexible Output:** Write results to files or standard output \
**Arbitrary Precision:** Support for numbers of any size using GMP library

## Requirements
C++20 compatible compiler \
[GMP Library installed](https://gmplib.org) \
POSIX-compliant system

## Building
**Clone the repository**
```
    git clone https://github.com/ITDestr/primality-test.git
    cd primality-test 
```

**If you have all the requirements** \
<code> make </code>

Currently support with makefile is very limited and not suitable for all pc, if you don't use homebrew for gmp installation you should change it

## Usage
<table>
    <tr>
        <th>Option</th>
        <th>Description</th>
    </tr>
    <tr>
        <td><code>-d, --digits N</code></td>
        <td>Generate prime with N decimal digits</td>
    </tr>
    <tr>
        <td><code>-b, --bits N</code></td>
        <td>Generate prime with N bits</td>
    </tr>
    <tr>
        <td><code>-r, --rounds N</code></td>
        <td>Miller-Rabin rounds (default: 20, or 5 to generate primes of 300 bits or more)</td>
    </tr>
    <tr>
        <td><code>-p, --prime VALUE</code></td>
        <td>Test if VALUE is prime</td>
    </tr>
    <tr>
        <td><code>-o, --output FILE</code></td>
        <td>Write result to file instead of stdout</td>
    </tr>
    <tr>
        <td><code>-v, --verbose</code></td>
        <td>Enable verbose logging with statistics</td>
    </tr>
    <tr>
        <td><code>-h, --help</code></td>
        <td>Show help message</td>
    </tr>
    <tr>
        <td><code>-V, --version</code></td>
        <td>Show version information</td>
    </tr>
</table>

## Examples

**Generate a 2048-bit prime (typical for RSA):** \
<code>./prime_utils.out -b 2048 </code>

**Generate a 100-digit prime with verbose output:** \
<code>./prime_utils.out --digits 100 --verbose </code>

**Test if a number is prime:** \
<code>./prime_utils.out --prime 982451653 </code>

**Generate prime and save to file:** \
<code>./prime_utils.out --bits 1024 -o prime.txt </code>

## API Usage example

```
#include "prime_utils.hpp"

// Generate a 256-bit prime
auto stats = prime_utils::prime()
    .bits(256)
    .rounds(30)
    .with_stats(true)
    .generate();

std::cout << "Generated prime: " << stats.value << std::endl;
std::cout << "Attempts: " << stats.attempts << std::endl;

// Test primality
bool is_prime = prime_utils::prime()
    .rounds(20)
    .test("982451653");
```

## Contributing
Contributions are welcome!

