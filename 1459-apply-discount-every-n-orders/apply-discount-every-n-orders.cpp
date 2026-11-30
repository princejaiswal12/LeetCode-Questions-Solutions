
class Cashier {
public:
    unordered_map<int, int> mp;
    int n, d, cnt = 0;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        d = discount;

        for (int i = 0; i < products.size(); i++) {
            mp[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        cnt++;

        double sum = 0;

        for (int i = 0; i < product.size(); i++) {
            sum += mp[product[i]] * amount[i];
        }

        if (cnt % n == 0) {
            sum = sum * (100 - d) / 100.0;
        }

        return sum;
    }
};

