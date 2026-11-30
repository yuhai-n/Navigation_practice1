#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

// 单个点的三维坐标
struct Myxyz {
    double x, y, z;
};

// 从 txt 文件读取点云，存入 vector（引用传参，避免整拷贝）
void rTXT(const string& txtname, vector<Myxyz>& data) {
    ifstream infile(txtname);
    if (!infile) {                     // 防呆：文件不存在 / 路径错误
        cerr << "[ERROR] cannot open: " << txtname << endl;
        return;
    }
    double x, y, z;
    while (infile >> x >> y >> z) {    // 流式提取，读到文件尾自动结束
        Myxyz p;
        p.x = x; p.y = y; p.z = z;
        data.push_back(p);
        cout << x << " " << y << " " << z << endl;
    }
    infile.close();
}

// 将点云写回 txt 文件（fixed：固定小数位，方便下游解析）
void sTXT(const string& txtname, const vector<Myxyz>& inData) {
    ofstream outfile(txtname);
    if (!outfile) {                    // 防呆：目录不存在 / 无写权限
        cerr << "[ERROR] cannot create: " << txtname << endl;
        return;
    }
    outfile << fixed;
    for (const auto& t : inData) {
        outfile << t.x << " " << t.y << " " << t.z << endl;
    }
    outfile.close();
}

// 三维欧氏距离累加，计算相邻点轨迹总长度（只读引用）
double routineSum(const vector<Myxyz>& data) {
    if (data.size() < 2) return 0.0;   // 不足两个点，不成轨迹
    double sum = 0.0;
    for (size_t i = 1; i < data.size(); ++i) {
        double dx = data[i].x - data[i - 1].x;
        double dy = data[i].y - data[i - 1].y;
        double dz = data[i].z - data[i - 1].z;
        sum += sqrt(dx * dx + dy * dy + dz * dz);
    }
    return sum;
}

int main() {
    try {
        vector<Myxyz> myData;                  // 点云容器
        rTXT("data/data.txt", myData);         // 1. 读入
        if (myData.empty()) {
            cerr << "[ERROR] no data loaded, exit." << endl;
            return 1;
        }
        cout << "Total trajectory length = "
             << routineSum(myData) << endl;    // 2. 轨迹总长度
        sTXT("output/output.txt", myData);     // 3. 写回标准化结果
        return 0;
    } catch (const exception& e) {             // 路径异常捕获
        cerr << "[ERROR] exception: " << e.what() << endl;
        return 1;
    }
}
