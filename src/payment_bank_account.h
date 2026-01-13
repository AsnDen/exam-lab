#include "payment_stategy.h"

class PaymentBankAccount : public PaymentStategy
{
    public:
        void pay() const override;
};
