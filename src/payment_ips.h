#include "payment_stategy.h"

class PaymentIPS : public PaymentStategy
{
    public:
        void pay() const override;
};
