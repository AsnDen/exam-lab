#include "payment_stategy.h"

class PaymentElectronicWallet : public PaymentStategy
{
    public:
        void pay() const override;
};
