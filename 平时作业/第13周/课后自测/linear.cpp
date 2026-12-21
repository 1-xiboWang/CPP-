#include <algorithm>
#include <cmath>
#include <iostream>
#include <numeric>
#include <vector>
#include <cassert>
using namespace std;

class Matrix {
protected:
    using Row=vector<double>;
    vector<Row> a;
public:
    explicit Matrix(vector<Row> rows):a(move(rows)) {
        for (const auto& row:a)
            if (row.size()!=a.size()) throw invalid_argument("square matrix required");
    }
};
class LinearEqu: public Matrix {
    Row b;
public:
    LinearEqu(vector<Row> rows,Row rhs):Matrix(move(rows)),b(move(rhs)) {
        if (b.size()!=a.size() || b.empty()) throw invalid_argument("bad dimensions");
    }
    bool solve(Row& x,double& det) const {
        // 全选主元。交换列会改变未知数的顺序，回代后按 col 还原。
        auto m=a; Row rhs=b;
        int n=int(a.size());
        vector<int> col(n); iota(col.begin(),col.end(),0);
        det=1;
        double scale=0;
        for (const auto& row:a) for (double v:row) scale=max(scale,abs(v));
        for (int k=0;k<n;++k) {
            int r=k,c=k;
            for (int i=k;i<n;++i) for (int j=k;j<n;++j)
                if (abs(m[i][j])>abs(m[r][c])) { r=i; c=j; }
            if (abs(m[r][c])<=scale*1e-14) { det=0; return false; }
            if (r!=k) { swap(m[k],m[r]); swap(rhs[k],rhs[r]); det=-det; }
            if (c!=k) {
                for (auto& row:m) swap(row[k],row[c]);
                swap(col[k],col[c]); det=-det;
            }
            det*=m[k][k];
            for (int i=k+1;i<n;++i) {
                double f=m[i][k]/m[k][k];
                for (int j=k;j<n;++j) m[i][j]-=f*m[k][j];
                rhs[i]-=f*rhs[k];
            }
        }
        x.assign(n,0);
        for (int i=n-1;i>=0;--i) {
            double t=rhs[i];
            for (int j=i+1;j<n;++j) t-=m[i][j]*x[col[j]];
            x[col[i]]=t/m[i][i];
        }
        for (int i=0;i<n;++i)
            assert(abs(inner_product(a[i].begin(),a[i].end(),x.begin(),0.)-b[i])<1e-9);
        return true;
    }
};
int main() {
    vector<double> rhs={1.8471,1.7471,1.6471,1.5471},x;
    vector<vector<double>> matrix={
        {0.2368,0.2471,0.2568,1.2671},{0.1968,0.2071,1.2168,0.2271},
        {0.1581,1.1675,0.1768,0.1871},{1.1161,0.1254,0.1397,0.1490}};
    for (int t=0;t<3;++t) {
        if (t==1) matrix[0][0]+=0.1;
        if (t==2) matrix[1]=matrix[0];
        LinearEqu equ(matrix,rhs);
        double det;
        bool ok=equ.solve(x,det);
        cout << "case " << t+1 << ", det(A)=" << det;
        if (ok) {
            cout << ", x =";
            for (double v:x) cout << ' ' << v;
        } else cout << ", no unique solution";
        cout << '\n';
        assert(ok==(t!=2));
    }
}
