/*
We are given a list of (axis-aligned) rectangles.  Each rectangle[i] = [x1, y1, x2, y2] , 
where (x1, y1) are the coordinates of the bottom-left corner, and (x2, y2) are 
the coordinates of the top-right corner of the ith rectangle.

Find the total area covered by all rectangles in the plane.  
Since the answer may be too large, return it modulo 10^9 + 7.
*/


int rectangleArea(vector<vector<int>>& rectangles) {
    const long long MOD = 1000000007;

    // 1. 收集所有矩形的边界坐标
    set<int> x, y;

    for (const auto& r : rectangles) {
        x.insert(r[0]);
        x.insert(r[2]);
        y.insert(r[1]);
        y.insert(r[3]);
    }

    vector<int> xx(x.begin(), x.end());
    vector<int> yy(y.begin(), y.end());

    // visited[j][k]：这个小格子的面积是否已经加过
    vector<vector<int>> visited(
        xx.size(), vector<int>(yy.size(), 0)
    );

    long long res = 0;

    for (const auto& r : rectangles) {
        // 2. 把实际坐标换成 xx、yy 中的下标
        int left = lower_bound(xx.begin(), xx.end(), r[0])
                   - xx.begin();
        int right = lower_bound(xx.begin(), xx.end(), r[2])
                    - xx.begin();
        int bottom = lower_bound(yy.begin(), yy.end(), r[1])
                     - yy.begin();
        int top = lower_bound(yy.begin(), yy.end(), r[3])
                  - yy.begin();

        // 3. 遍历这个矩形覆盖的所有小格子
        for (int j = left; j < right; ++j) {
            for (int k = bottom; k < top; ++k) {
                if (visited[j][k]) continue;

                visited[j][k] = 1;

                long long width = (long long)xx[j + 1] - xx[j];
                long long height = (long long)yy[k + 1] - yy[k];

                res = (res + width * height) % MOD;
            }
        }
    }

    return res;
}
