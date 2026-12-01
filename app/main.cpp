#include "taxcalc/tax_calculator.hpp"

#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>

namespace {

void printUsage(const char* prog) {
    std::cerr << "Usage: " << prog << " <annual_income_in_rupees>\n"
              << "Example: " << prog << " 1800000\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }

    try {
        const std::string arg = argv[1];
        std::size_t used = 0;
        long long income = 0;
        try {
            income = std::stoll(arg, &used);
        } catch (const std::exception&) {
            used = 0;
        }
        if (arg.empty() || used != arg.size()) {
            throw std::invalid_argument("income must be a whole number, got '" + arg + "'");
        }

        const auto rules = taxcalc::newRegimeFY2025_26();
        const auto r = taxcalc::calculateTax(income, rules);

        std::cout << rules.name << "\n"
                  << "Gross income   : " << r.grossIncome << "\n"
                  << "Taxable income : " << r.taxableIncome << "\n"
                  << "Slab tax       : " << r.baseTax << "\n"
                  << "Rebate         : " << r.rebate << "\n"
                  << "Cess           : " << r.cess << "\n"
                  << "Total tax      : " << r.totalTax << "\n";
        return EXIT_SUCCESS;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }
}
