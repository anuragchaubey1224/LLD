// E-commerce discount system

#include <iostream>
#include <memory>
#include <string>

using namespace std;

// 1. Strategy Interface
class DiscountStrategy{
    public:
        virtual ~DiscountStrategy() = default; // to avoid any menory leak
        virtual double applyDiscount(double amount) const = 0;
};

// 2. Concrete strategies

class NoDiscount : public DiscountStrategy{
    public:
        double applyDiscount(double amount) const override{
            cout<<"no discount applied!\n";
            return amount;
        }
};

class FlatDiscount : public DiscountStrategy{
    private:
        double discountAmount;
    public:
        // constructor to take the discount amount from user
        FlatDiscount(double discountAmount): discountAmount(discountAmount){}

        double applyDiscount(double amount) const override{
            if(amount > discountAmount){
                cout<<" discount applied \n";
                return (amount - discountAmount);
            }
            else{
                cout<<"you have a special offer! you can have this item free of cost\n";
                return 0.0;
            }
        }
};

class PercentageDiscount : public DiscountStrategy{
    private:
        double percentDiscount;
    public:
        PercentageDiscount(double percentDiscount): percentDiscount(percentDiscount){}

        double applyDiscount(double amount) const override{
            if(percentDiscount < 0 || percentDiscount > 100){
                cout<<"invalid discount percentage!\n";
                return -1;
            }

            else{
                return (amount * (100 - percentDiscount))/100;
            }
        }
};


// 3. context class
class ShoppingCart{
    private:
        double totalAmount;
        // HAS-A relationship (shopping cart has discount strategy)
        unique_ptr<DiscountStrategy>strategy;

    public:
        // constructor : default strategy (no discount)
        ShoppingCart(double amount): totalAmount(amount), strategy(make_unique<NoDiscount>()){}

        // runtime par strategy swap kare
        void setDiscountStrategy(unique_ptr<DiscountStrategy> newStrategy){
            strategy = std::move(newStrategy);
        }

        // final payable amount 
        void checkout() const{
            if(!strategy){
                cout<<"no discount strategy set!\n";
                return;
            }

            double finalamount = strategy->applyDiscount(totalAmount);
            cout<<"original amount : "<<totalAmount<< " | final payable amount : "<<finalamount<<"\n\n";
        }
};


int main(){
    ShoppingCart cart(1000.0);

    // default (no discount)
    cart.checkout();

    // flat discount
    cart.setDiscountStrategy(make_unique<PercentageDiscount>(20));
    cart.checkout();

    // switch to 200 rs flat off
    cart.setDiscountStrategy(make_unique<FlatDiscount>(200));
    cart.checkout();
}