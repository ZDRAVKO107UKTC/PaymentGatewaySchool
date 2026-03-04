#include <iostream>
#include <memory>
#include <string>

class PaymentGateway {
public:
    virtual ~PaymentGateway() = default;
    virtual void processPayment(double amount) = 0;
};

class PayPalGateway final : public PaymentGateway {
public:
    void processPayment(double amount) override {
        std::cout << "[PayPal]: Processing payment of $" << amount << "\n";
    }
};

class StripeGateway final : public PaymentGateway {
public:
    void processPayment(double amount) override {
        std::cout << "[Stripe]: Processing payment of $" << amount << "\n";
    }
};

class PaymentFactory {
public:
    static std::unique_ptr<PaymentGateway> create(const std::string& type) {
        if (type == "paypal") {
            return std::make_unique<PayPalGateway>();
        }
        if (type == "stripe") {
            return std::make_unique<StripeGateway>();
        }
        return nullptr;
    }
};

int main() {
    auto paypal = PaymentFactory::create("paypal");
    if (paypal) {
        paypal->processPayment(49.99);
    } else {
        std::cout << "Unknown payment type: paypal\n";
    }

    auto stripe = PaymentFactory::create("stripe");
    if (stripe) {
        stripe->processPayment(120.00);
    } else {
        std::cout << "Unknown payment type: stripe\n";
    }

    auto unknown = PaymentFactory::create("applepay");
    if (!unknown) {
        std::cout << "Unknown payment type: applepay\n";
    }

    return 0;
}