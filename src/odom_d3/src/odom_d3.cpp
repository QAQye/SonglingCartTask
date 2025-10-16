#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

// 最小二乘法求线性回归参数 y = a + b*x
void linearRegression(const vector<double>& x, const vector<double>& y, double& a, double& b) {
    int n = x.size();
    double sum_x = 0, sum_y = 0, sum_xy = 0, sum_x2 = 0;
    for (int i = 0; i < n; ++i) {
        sum_x += x[i];
        sum_y += y[i];
        sum_xy += x[i] * y[i];
        sum_x2 += x[i] * x[i];
    }

    double mean_x = sum_x / n;
    double mean_y = sum_y / n;

    b = (sum_xy - n * mean_x * mean_y) / (sum_x2 - n * mean_x * mean_x);
    a = mean_y - b * mean_x;
}

int main() {
    vector<double> actual, predicted;
    string filename = "./data.csv";   // 你的 CSV 文件名
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "无法打开文件: " << filename << endl;
        return 1;
    }
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;  // 跳过空行
        stringstream ss(line);
        string x_str, y_str;
        if (getline(ss, x_str, ',') && getline(ss, y_str)) {
            double x = stod(x_str);
            double y = stod(y_str);
            actual.push_back(x);
            predicted.push_back(y);
        }
    }
    file.close();
    if (actual.empty()) {
        cerr << "没有读取到有效数据，请检查文件格式！" << endl;
        return 1;
    }
    // 计算线性回归
    double a, b;
    linearRegression(actual, predicted, a, b);
    cout << "线性回归方程: y = " << a << " + " << b << " * x" << endl;
    return 0;
}
