#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <memory>
using namespace std;

// 品牌
class Brand
{
private:
    string name;      // 名称
    string describes; // 简介
    // todo

public:
    Brand(string s, string des) : name(s), describes(des) {}
    bool operator<(const Brand &other) const
    {
        return name < other.name;
    }
    // 显示品牌信息
    void show() { cout << name << "\t" << describes << endl; }
    // 获取品牌名称
    string getName() { return name; }
    // 获取品牌简介
    string getDescribes() const { return describes; }
};

// 产品
class Product
{
private:
    string name;             // 名称
    int price;               // 价格
    shared_ptr<Brand> brand; // 品牌

public:
    Product(string n, int p, shared_ptr<Brand> b) : name(n), price(p), brand(b) {}
    bool operator<(const Product &other) const
    {
        if (price == other.price)
            return name < other.name;
        return price < other.price;
    }
    // 显示产品信息
    void show()
    {
        cout << name << "\t" << price << "\t" << brand->getName() << endl;
    }
    // 获取产品名称
    string getName() { return name; }
    // 获取产品价格
    int getPrice() { return price; }
    // 获取产品品牌
    Brand &getBrand() { return *brand; }
};

// 订单项
class Order
{
private:
    shared_ptr<Product> product; // 产品
    int num;                     // 数量

public:
    Order(shared_ptr<Product> p, int n) : product(p), num(n) {}
    bool operator<(const Order &other) const
    {
        if (num == other.num)
            return product < other.product;
        return num < other.num;
    }
    // 显示订单项信息
    void show()
    {
        cout << product->getName() << "\t" << num << endl;
    }
    // 获取产品
    shared_ptr<Product> getProduct() { return product; }
    // 获取数量
    int getNum() { return num; }
};

// 订单
class OrderList
{
private:
    int no;                           // 编号
    string date;                      // 日期
    int amount;                       // 总金额
    string customerName;              // 客户名称 //todo 直接指向客户
    vector<shared_ptr<Order>> orders; // 订单项  //todo map

    // 计算订单总金额
    int calculateAmount()
    {
        int total = 0;
        for (auto &order : orders)
        {
            total += order->getProduct()->getPrice() * order->getNum();
        }
        return total;
    }

public:
    OrderList(int n, string d, string cn, vector<shared_ptr<Order>> o)
        : no(n), date(d), customerName(cn), orders(o)
    {
        amount = calculateAmount();
    }
    bool operator<(const OrderList &other) const
    {
        return no < other.no;
    }
    // 显示订单信息
    void show()
    {
        cout << "订单编号：\t订单日期\t客户名称\t总金额\t" << endl;
        cout << no << "\t\t" << date << "\t" << customerName << "\t\t" << amount << endl;
        cout << "商品名称\t数量" << endl;
        for (auto &order : orders)
        {
            order->show();
        }
        cout << endl;
    }
    // 获取订单编号
    int getAmount() const { return amount; }
};

// 客户
class Customer
{
private:
    string name;                              // 名称
    string tel;                               // 电话
    vector<shared_ptr<OrderList>> orderLists; // 多项订单

public:
    Customer(string n, string t) : name(n), tel(t) {}
    bool operator<(const Customer &other) const
    {
        if (tel == other.tel)
            return tel < other.tel;
        return name < other.name;
    }
    // todo 创建订单并返回
    // 添加订单
    void addOrder(shared_ptr<OrderList> order)
    {
        orderLists.push_back(order);
    }
    // 显示客户信息
    void show()
    {
        cout << "客户信息：" << endl;
        cout << "姓名：" << name << "\t电话：" << tel << endl;
        cout << "总交易额度：" << getTotalAmount() << endl; // 新增这一行
        cout << "订单信息：" << endl;
        for (auto &orderList : orderLists)
        {
            orderList->show();
        }
        cout << endl;
    }
    // 获取总交易额度
    int getTotalAmount() const
    {
        int total = 0;
        for (const auto &orderList : orderLists)
        {
            total += orderList->getAmount();
        }
        return total;
    }
    // 获取客户姓名
    string getName() const { return name; }
    // 获取客户电话
    string getTel() const { return tel; }
};

int main()
{
    // 存储所有品牌和产品的集合
    set<shared_ptr<Brand>> brands;
    set<shared_ptr<Product>> products;

    // 1. 创建品牌
    auto nike = make_shared<Brand>("Nike", "运动鞋品牌");
    brands.insert(nike);
    auto adidas = make_shared<Brand>("Adidas", "运动鞋品牌");
    brands.insert(adidas);
    auto apple = make_shared<Brand>("Apple", "电子产品品牌");
    brands.insert(apple);
    auto huawei = make_shared<Brand>("Huawei", "电子产品品牌");
    brands.insert(huawei);
    auto dior = make_shared<Brand>("迪奥", "香水品牌");
    brands.insert(dior);

    // 2. 创建产品
    auto nikeAirMax = make_shared<Product>("Nike Air Max", 1000, nike);
    products.insert(nikeAirMax);
    auto nikeAir7 = make_shared<Product>("Nike Air 7", 899, nike);
    products.insert(nikeAir7);
    auto adidasBlue = make_shared<Product>("Adidas blue", 1299, adidas);
    products.insert(adidasBlue);
    auto adidasBlack = make_shared<Product>("Adidas black", 1899, adidas);
    products.insert(adidasBlack);
    auto iPhone13 = make_shared<Product>("iPhone 13", 6999, apple);
    products.insert(iPhone13);
    auto iPhone12 = make_shared<Product>("iPhone 12", 5999, apple);
    products.insert(iPhone12);
    auto huaweiMate40 = make_shared<Product>("HUAWEI Mate 40", 4999, huawei);
    products.insert(huaweiMate40);
    auto huaweiMate30 = make_shared<Product>("HUAWEI Mate 30", 3999, huawei);
    products.insert(huaweiMate30);
    auto dior001 = make_shared<Product>("Dior 001", 999, dior);
    products.insert(dior001);
    auto dior002 = make_shared<Product>("Dior 002", 1999, dior);
    products.insert(dior002);

    // 3. 创建客户
    auto c1 = make_shared<Customer>("张三", "13537544444");
    auto c2 = make_shared<Customer>("李四", "13537544445");

    // 4. 创建订单
    vector<shared_ptr<Order>> orderlist1;
    orderlist1.push_back(make_shared<Order>(nikeAirMax, 2));
    orderlist1.push_back(make_shared<Order>(nikeAir7, 3));
    c1->addOrder(make_shared<OrderList>(1, "2022-01-01", c1->getName(), orderlist1));

    vector<shared_ptr<Order>> orderlist2;
    orderlist2.push_back(make_shared<Order>(adidasBlue, 1));
    orderlist2.push_back(make_shared<Order>(adidasBlack, 1));
    c1->addOrder(make_shared<OrderList>(2, "2022-01-02", c1->getName(), orderlist2));

    vector<shared_ptr<Order>> orderlist3;
    orderlist3.push_back(make_shared<Order>(dior001, 1));
    c2->addOrder(make_shared<OrderList>(3, "2022-01-03", c2->getName(), orderlist3));

    vector<shared_ptr<Order>> orderlist4;
    orderlist4.push_back(make_shared<Order>(dior002, 1));
    c2->addOrder(make_shared<OrderList>(4, "2022-01-04", c2->getName(), orderlist4));

    // 5. 输出客户信息
    c1->show();
    c2->show();

    // 6. 输出所有品牌
    cout << "————————————————————————————————" << endl;
    cout << "所有品牌列表：" << endl;
    cout << "名称：\t简介：" << endl;
    for (const auto brandPtr : brands)
    {
        cout << brandPtr->getName() << "\t" << brandPtr->getDescribes() << endl;
    }

    // 7. 输出所有产品
    cout << "————————————————————————————————" << endl;
    cout << "所有产品列表：" << endl;
    cout << "名称：\t\t价格：\t品牌：" << endl;
    for (const auto productPtr : products)
    {
        cout << productPtr->getName() << "\t"
             << productPtr->getPrice() << "\t"
             << productPtr->getBrand().getName() << endl;
    }
    return 0;
}