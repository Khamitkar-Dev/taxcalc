#include "taxcalc/tax_calculator.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace taxcalc {

TaxRules newRegimeFY2025_26() {
    return TaxRules{
        "New regime FY 2025-26 (simplified)",
        {
            {0, 0.00},
            {400'000, 0.05},
            {800'000, 0.10},
            {1'200'000, 0.15},
            {1'600'000, 0.20},
            {2'000'000, 0.25},
            {2'400'000, 0.30},
        },
        75'000,     // standard deduction
        1'200'000,  // rebate: no tax if taxable income <= 12 lakh
        0.04,       // 4% cess
    };
}

namespace {

void validate(const TaxRules& rules) {
    if (rules.slabs.empty() || rules.slabs.front().lower != 0) {
        throw std::invalid_argument("rules: first slab must start at 0");
    }
    const bool sorted = std::is_sorted(rules.slabs.begin(), rules.slabs.end(),
                                       [](const Slab& a, const Slab& b) { return a.lower < b.lower; });
    if (!sorted) {
        throw std::invalid_argument("rules: slabs must be sorted by lower bound");
    }
}

std::int64_t slabTax(std::int64_t taxable, const std::vector<Slab>& slabs) {
    double tax = 0.0;
    for (std::size_t i = 0; i < slabs.size(); ++i) {
        const std::int64_t lower = slabs[i].lower;
        if (taxable <= lower) {
            break;
        }
        const std::int64_t upper = (i + 1 < slabs.size()) ? slabs[i + 1].lower : taxable;
        const std::int64_t portion = std::min(taxable, upper) - lower;
        tax += static_cast<double>(portion) * slabs[i].rate;
    }
    return static_cast<std::int64_t>(std::llround(tax));
}

}  // namespace

TaxResult calculateTax(std::int64_t grossIncome, const TaxRules& rules) {
    if (grossIncome < 0) {
        throw std::invalid_argument("income cannot be negative");
    }
    validate(rules);

    TaxResult r;
    r.grossIncome = grossIncome;
    r.taxableIncome = std::max<std::int64_t>(0, grossIncome - rules.standardDeduction);
    r.baseTax = slabTax(r.taxableIncome, rules.slabs);
    r.rebate = (r.taxableIncome <= rules.rebateLimit) ? r.baseTax : 0;

    const std::int64_t afterRebate = r.baseTax - r.rebate;
    r.cess = static_cast<std::int64_t>(std::llround(static_cast<double>(afterRebate) * rules.cessRate));
    r.totalTax = afterRebate + r.cess;
    return r;
}

}  // namespace taxcalc
