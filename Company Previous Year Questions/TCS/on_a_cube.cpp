#include <bits/stdc++.h>
using namespace std;

#define PI 3.142

double round_of(double n, int p)
{
    double x = pow(10, p);
    return round(n * x) / x;
}

double euclidean_distance_3d(vector<int> &point1, vector<int> &point2)
{
    double distance = 0.0;

    for (int i = 0; i < 3; i++)
    {
        distance += (point1[i] - point2[i]) * (point1[i] - point2[i]);
    }
}

pair<int, int> plane(vector<int> &point, int a)
{
    if (point[0] == 0 && point[0] == a)
    {
        return make_pair(1, point[0]);
    }

    if (point[1] == 0 && point[1] == a)
    {
        return make_pair(2, point[1]);
    }

    if (point[2] == 0 && point[2] == a)
    {
        return make_pair(3, point[2]);
    }

    return make_pair(-1, -1);
}

double get_distance_on_same_plane(vector<int> &point1, vector<int> &point2)
{
    return PI / 3 * euclidean_distance_3d(point1, point2);
}

double get_distance_on_perpendicular_plane(vector<int> &point1, vector<int> &point2, int a)
{
}

double get_distance_on_parallel_plane(vector<int> &point1, vector<int> &point2, int a)
{
}

double get_distance(vector<int> &point1, vector<int> &point2, int a)
{
    pair<int, int> plane1 = plane(point1, a);
    pair<int, int> plane2 = plane(point2, a);

    if (plane1 == plane2)
    {
        return get_distance_on_same_plane(point1, point2);
    }

    if (abs(plane1.second - plane2.second) == a)
    {
        return get_distance_on_parallel_plane(point1, point2, a);
    }

    if (plane1.first != plane2.first)
    {
        return get_distance_on_perpendicular_plane(point1, point2, a);
    }
}

double find_min_distance(vector<vector<int>> &points, int a)
{
    double ans = 0;
    int n = points.size();

    for (int i = 0; i < n; i++)
    {
        ans += round_of(get_distance(points[i], points[i + 1], a), 2);
    }
}

int main()
{
    int a, n;
    cin >> a >> n;

    vector<vector<int>> points(n, vector<int>(3));

    for (int i = 0; i < n; i++)
    {
        cin >> points[i][0] >> points[i][1] >> points[i][2];
    }

    double ans = find_min_distance(points, a);
    cout << ans << "\n";

    return 0;
}