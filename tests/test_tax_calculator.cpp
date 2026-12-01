#define BOOST_TEST_MODULE TaxCalcTests
#include <boost/test/unit_test.hpp>

#include "taxcalc/tax_calculator.hpp"

#include <stdexcept>

using taxcalc::calculateTax;
using taxcalc::newRegimeFY2025_26;

BOOST_AUTO_TEST_SUITE(NewRegime)

BOOST_AUTO_TEST_CASE(zero_income_has_no_tax) {
    const auto r = calculateTax(0, newRegimeFY2025_26());
    BOOST_TEST(r.taxableIncome == 0);
    BOOST_TEST(r.totalTax == 0);
}

BOOST_AUTO_TEST_CASE(income_below_standard_deduction_is_not_taxable) {
    const auto r = calculateTax(50'000, newRegimeFY2025_26());
    BOOST_TEST(r.taxableIncome == 0);
    BOOST_TEST(r.totalTax == 0);
}

BOOST_AUTO_TEST_CASE(rebate_makes_tax_zero_up_to_12_lakh_taxable) {
    // 12.75 lakh gross - 75k standard deduction = 12 lakh taxable
    const auto r = calculateTax(1'275'000, newRegimeFY2025_26());
    BOOST_TEST(r.taxableIncome == 1'200'000);
    BOOST_TEST(r.baseTax == 60'000);
    BOOST_TEST(r.rebate == 60'000);
    BOOST_TEST(r.totalTax == 0);
}

BOOST_AUTO_TEST_CASE(just_above_rebate_limit_pays_full_slab_tax) {
    // Marginal relief is not modelled yet (see README TODO).
    const auto r = calculateTax(1'275'001, newRegimeFY2025_26());
    BOOST_TEST(r.rebate == 0);
    BOOST_TEST(r.totalTax == 62'400);
}

BOOST_AUTO_TEST_CASE(eighteen_lakh_income) {
    // taxable 17.25L: 20k + 40k + 60k + 25k = 1,45,000; cess 5,800
    const auto r = calculateTax(1'800'000, newRegimeFY2025_26());
    BOOST_TEST(r.baseTax == 145'000);
    BOOST_TEST(r.cess == 5'800);
    BOOST_TEST(r.totalTax == 150'800);
}

BOOST_AUTO_TEST_CASE(thirty_lakh_income_reaches_top_slab) {
    // taxable 29.25L: 3,00,000 up to 24L + 5.25L * 30% = 4,57,500; cess 18,300
    const auto r = calculateTax(3'000'000, newRegimeFY2025_26());
    BOOST_TEST(r.baseTax == 457'500);
    BOOST_TEST(r.totalTax == 475'800);
}

BOOST_AUTO_TEST_CASE(negative_income_throws) {
    BOOST_CHECK_THROW(calculateTax(-1, newRegimeFY2025_26()), std::invalid_argument);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(RulesValidation)

BOOST_AUTO_TEST_CASE(empty_slabs_throw) {
    auto rules = newRegimeFY2025_26();
    rules.slabs.clear();
    BOOST_CHECK_THROW(calculateTax(100'000, rules), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(unsorted_slabs_throw) {
    auto rules = newRegimeFY2025_26();
    std::swap(rules.slabs[1], rules.slabs[2]);
    BOOST_CHECK_THROW(calculateTax(100'000, rules), std::invalid_argument);
}

BOOST_AUTO_TEST_SUITE_END()
