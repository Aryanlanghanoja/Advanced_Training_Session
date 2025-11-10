#include <bits/stdc++.h>
#include <chrono>
using namespace std;

double cauchy_bound(const vector<double> &coeff)
{
    int n = coeff.size() - 1; 
    double a0 = coeff[0];

    if (a0 == 0)
    {
        cerr << "Leading coefficient cannot be zero.\n";
        exit(1);
    }

    // Normalize coefficients
    vector<double> norm;

    for (int i = 1; i <= n; i++)
    {
        norm.push_back(fabs(coeff[i] / a0));
    }

    double R = 1.0 + *max_element(norm.begin(), norm.end());
    return R;
}

void make_intervals(double R, vector<pair<double, double>> &intervals)
{
    double step = 0.1; // smaller step
    double start = -R;
    double end = R;
    for (double x = start; x < end; x += step)
    {
        intervals.push_back({x, x + step});
    }

    cout << "Total intervals: " << intervals.size() << "\n";
}

double calculate_error(double prev, double curr)
{
    double diff = abs(curr - prev);
    double denom = min(abs(prev), abs(curr));

    return (diff / denom) * 100;
}

void take_input(int &n, vector<double> &coeffs)
{

    for (int i = 0; i <= n; i++)
    {
        cin >> coeffs[i];
    }
}

double get_val(double root, vector<double> &coeffs)
{
    int n = coeffs.size() - 1;
    double mult = 1;
    double sum = 0;
    for (int i = n; i >= 0; i--)
    {
        sum += mult * coeffs[i];
        mult *= root;
    }
    return sum;
}

double find_root(double a, double b, vector<double> &coeffs, double &t)
{
    double mid = (a + b) / 2.0;
    double f_mid = get_val(mid, coeffs);

    if (fabs(f_mid) < t || fabs(b - a) < t)
    {
        return mid;
    }

    double f_a = get_val(a, coeffs);

    if (f_a * f_mid < 0)
    {
        return find_root(a, mid, coeffs, t);
    }

    else
    {
        return find_root(mid, b, coeffs, t);
    }
}

void solve(vector<double> &coeffs, double &t, set<double> &roots)
{
    int n = coeffs.size() - 1;
    double R = cauchy_bound(coeffs);

    vector<pair<double, double>> intervals;
    make_intervals(R, intervals);

    for (pair<double, double> interval : intervals)
    {
        double a = interval.first;
        double b = interval.second;

        double v1 = get_val(a, coeffs);
        double v2 = get_val(b, coeffs);

        if (v1 == 0)
        {
            roots.insert(a);
        }

        else if (v2 == 0)
        {
            roots.insert(b);
        }

        else if (v1 * v2 < 0)
        {
            roots.insert(find_root(a, b, coeffs, t));
        }
    }
}

void give_output(set<double> &roots)
{
    for (double root : roots)
    {
        cout << root << " ";
    }
    cout << "\n";
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<double> coeffs(n + 1, 0);
    set<double> roots;

    take_input(n, coeffs);

    double t;
    cin >> t;

    auto start = chrono::high_resolution_clock::now();
    solve(coeffs, t, roots);
    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double, std::nano> duration = end - start;
    cout << "\nExecution Time: " << duration.count() << " ns\n";
    cout << endl;

    give_output(roots);

    return 0;
}