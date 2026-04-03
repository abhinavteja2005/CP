/*
 * ==== Convex Hull (Monotone Chain) ====
 *
 * Finds the smallest convex polygon that encloses all given points.
 *
 * Core Idea (Monotone Chain):
 * 1. Sort all points lexicographically (by x, then y).
 * 2. Build the "Lower Hull" (bottom part):
 * - Iterate through sorted points.
 * - Maintain a stack/vector `hull`.
 * - For a new point `p`, check if adding it would create a "right turn"
 * (or a collinear segment) with the last two points on the hull.
 * - If it does, pop from the hull until it creates a "left turn".
 * - Push `p` onto the hull.
 * 3. Build the "Upper Hull" (top part):
 * - Do the same thing, but iterate through the sorted points in REVERSE.
 * 4. Combine the lower and upper hulls.
 *
 * 
 *
 * Complexity:
 * - O(N log N) (dominated by the initial sort).
 *
 * How to use:
 * 1. Create a `ConvexHull` object.
 * 2. `vector<Point> my_points = {{0, 0}, {1, 5}, ...};`
 * 3. `vector<Point> hull = ch.build_hull(my_points);`
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Use long long for coordinates to avoid overflow in cross product
#define int long long

struct Point {
    int x, y;

    // Sort by x, then y
    bool operator<(const Point& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
    // Check for duplicate points
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

class ConvexHull {
public:
    /**
     * @brief Calculates the cross product (P1 - P0) x (P2 - P0).
     * @return > 0 if P2 is to the left of the line P0->P1 (ccw turn)
     * < 0 if P2 is to the right of the line P0->P1 (cw turn)
     * = 0 if P0, P1, P2 are collinear
     */
    int cross_product(Point a, Point b, Point c) {
        // (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x)
        return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    }

    /**
     * @brief Builds the convex hull using the Monotone Chain algorithm.
     * @param points A vector of Point objects.
     * @return A vector of points in the convex hull, in counter-clockwise order.
     */
    vector<Point> build_hull(vector<Point>& points) {
        int n = points.size();
        if (n <= 2) return points;

        // 1. Sort points
        sort(points.begin(), points.end());
        
        // Remove duplicates (optional but good practice)
        points.erase(unique(points.begin(), points.end()), points.end());
        n = points.size();
        if (n <= 2) return points;

        vector<Point> hull;

        // 2. Build Lower Hull
        for (int i = 0; i < n; ++i) {
            // We need at least 2 points in the hull to check for a turn
            // `cross_product <= 0` means it's a right turn or collinear
            // (change to `< 0` to include collinear points on the hull)
            while (hull.size() >= 2 && cross_product(hull[hull.size() - 2], hull.back(), points[i]) <= 0) {
                hull.pop_back();
            }
            hull.push_back(points[i]);
        }

        // 3. Build Upper Hull
        // We save the size of the lower hull to avoid re-adding the last point
        int lower_hull_size = hull.size();
        
        // Iterate in reverse, skipping the last point (already in hull)
        for (int i = n - 2; i >= 0; --i) {
            while (hull.size() > lower_hull_size && cross_product(hull[hull.size() - 2], hull.back(), points[i]) <= 0) {
                hull.pop_back();
            }
            hull.push_back(points[i]);
        }

        // 4. Combine
        // The first and last points are the same, remove the duplicate
        hull.pop_back();

        return hull;
    }
};

// --- Example Usage ---
int32_t main() {
    ConvexHull ch;
    
    vector<Point> points = {
        {0, 3}, {1, 1}, {2, 2}, {4, 4},
        {0, 0}, {1, 2}, {3, 1}, {3, 3}
    };

    vector<Point> hull = ch.build_hull(points);

    cout << "Points in the Convex Hull (CCW order):" << endl;
    for (const auto& p : hull) {
        cout << "(" << p.x << ", " << p.y << ")" << endl;
    }
    // Expected: (0, 0), (3, 1), (4, 4), (0, 3)
    
    return 0;
}