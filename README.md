# TaxCalc
![CI](https://github.com/Khamitkar-Dev/taxcalc/actions/workflows/ci.yml/badge.svg)

A small Modern C++ (C++17) income-tax calculator, used as a learning project for DevOps:
Linux builds, CI/CD, Docker, cloud deployment, Kubernetes, Terraform and monitoring.

The tax rules are a **simplified** version of India's new regime slabs for FY 2025-26
(standard deduction, rebate up to 12 lakh taxable income, 4% cess). It is not tax advice:
surcharge and marginal relief are not modelled.

## Build and test (Ubuntu / WSL2)

```bash
sudo apt install -y build-essential cmake libboost-test-dev
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/taxcalc 1800000
```

## Project layout

```
include/taxcalc/   public header
src/               calculation logic (taxcalc_core library)
app/               command-line program
tests/             Boost.Test unit tests
.github/workflows/ CI pipeline (GitHub Actions)
```

## Roadmap

- [x] Phase 1: Linux build with CMake + Boost.Test
- [x] Phase 2 (start): GitHub Actions CI on Ubuntu
- [ ] Phase 2: add a Windows (MSVC) CI job
- [ ] Phase 3: HTTP API (`POST /calculate`) + Dockerfile
- [ ] Phase 4: deploy to Azure Container Apps
- [ ] Phase 5: Kubernetes (AKS) + Helm
- [ ] Phase 6: Terraform for Azure resources
- [ ] Phase 7: `/metrics` endpoint, Prometheus and Grafana
- [ ] TODO: marginal relief just above the rebate limit
