#ifndef SRC_PAYMENT_STRATEGY_H
#define SRC_PAYMENT_STRATEGY_H

class PaymentStategy
{
    public:
        virtual void pay() const = 0;

        virtual ~PaymentStategy() = default;
};

#endif // SRC_PAYMENT_STRATEGY_H
