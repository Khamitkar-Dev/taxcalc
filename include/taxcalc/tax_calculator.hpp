#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace taxcalc {

// One slab: income above `lower` (up to the next slab's lower bound) is taxed at `rate`.
struct Slab {
    std::int64_t lower;  // in rupees
    double rate;         // 0.05 == 5%
};

// Rules for one tax regime. Kept as data so new years/regimes can be added
// without touching the calculation code.
struct TaxRules {
    std::string name;
    std::vector<Slab> slabs;          // sorted by `lower`, first slab starts at 0
    std::int64_t standardDeduction;   // for salaried individuals
    std::int64_t rebateLimit;         // taxable income up to this => tax is zero (Sec 87A style)
    double cessRate;                  // health & education cess on tax
};

struct TaxResult {
    std::int64_t grossIncome = 0;
    std::int64_t taxableIncome = 0;
    std::int64_t baseTax = 0;
    std::int64_t rebate = 0;
    std::int64_t cess = 0;
    std::int64_t totalTax = 0;
};

// Simplified India "new regime" rules (FY 2025-26 slabs) for learning purposes.
// Not tax advice: no surcharge, no marginal relief.
TaxRules newRegimeFY2025_26();

// Throws std::invalid_argument for negative income or malformed rules.
TaxResult calculateTax(std::int64_t grossIncome, const TaxRules& rules);

}  // namespace taxcalc
