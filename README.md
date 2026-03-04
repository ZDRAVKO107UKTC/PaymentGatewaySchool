# PaymentGateway (Factory Pattern) — C++

This project demonstrates a simple payment processing system using the **Factory (Simple Factory) pattern** to create different payment gateway objects without coupling the code to concrete implementations.

## Features
- Common abstraction: `PaymentGateway` with `processPayment(double amount)`
- Concrete gateways:
  - `PayPalGateway`
  - `StripeGateway`
- Object creation via `PaymentFactory::create(const std::string& type)`
- Uses **`std::unique_ptr`** and **`std::make_unique`** (no raw pointers)
- Safe handling of unknown gateway types (returns `nullptr`)

## Project Structure
- `main.cpp` — contains the interface, implementations, factory, and a demo in `main()`
- `CMakeLists.txt` — CMake build configuration

## How It Works
1. Client code asks the factory for a gateway by string type (e.g., `"paypal"`, `"stripe"`).
2. The factory returns a `std::unique_ptr<PaymentGateway>`:
   - `"paypal"` → `PayPalGateway`
   - `"stripe"` → `StripeGateway`
   - unknown type → `nullptr`
3. The client checks for `nullptr` and then calls `processPayment(amount)`.

## Build & Run (CLion / CMake)
### Option A: Using CLion
1. Open the project folder in CLion.
2. Click **Run** on the default configuration.

### Option B: Command line (CMake)
From the project root:
```

bash cmake -S . -B cmake-build-debug cmake --build cmake-build-debug ./cmake-build-debug/CLionProjectsPaymentGatewaySchool```

> On Windows, the executable will be in `cmake-build-debug\` and may have a `.exe` extension.

## Example Output
```

text [PayPal]: Processing payment of 49.99 [Stripe]: Processing payment of120 Unknown payment type: applepay``` 

## Extending the System
To add a new payment method (e.g., Apple Pay):
1. Create a new class `ApplePayGateway : public PaymentGateway` and override `processPayment`.
2. Update `PaymentFactory::create()` to handle `"applepay"` and return `std::make_unique<ApplePayGateway>()`.

## Notes
- The Factory pattern keeps object creation logic centralized and makes it easier to add new payment providers later.
- `std::unique_ptr` ensures automatic memory management and prevents leaks.
```
