#include <iostream>
#include <utility>
#include <vector>
#include <limits>
#include <cassert>

inline bool DoubleEq(double a, double b) {
    return fabs(a - b) < std::numeric_limits<double>::epsilon();
}

struct Point {
    double x;
    double y;
};

std::ostream& operator<<(std::ostream& os, const Point& p) {
    return os << p.x << ", " << p.y;
}

bool BetweenPoints(Point start, Point end, Point probe) {
    if (DoubleEq(start.x, end.x)) {
        return DoubleEq(probe.x, start.x);
    }
    if (DoubleEq(start.y, end.y)) {
        return DoubleEq(probe.y, start.y);
    }
    return DoubleEq((probe.x - start.x) / (end.x - start.x),
        (probe.y - start.y) / (end.y - start.y));
}

class IGeometryObject {
    virtual Point GetCenter() = 0;
    virtual std::pair<Point, Point> GetBounds() = 0;
    virtual bool CollidesPoint(Point p) = 0;
    virtual void PrintInfo(std::ostream& os) = 0;
};


class LineSegment : IGeometryObject {
public:
    LineSegment(Point start, Point end)
        : m_start(start)
        , m_end(end)
    {
    }

    Point GetCenter() override {
        return Point{ (m_start.x + m_end.x) / 2, (m_start.y + m_end.y) / 2 };
    }

    std::pair<Point, Point> GetBounds() override {
        Point top_left = Point{ std::min(m_start.x, m_end.x), std::max(m_start.y, m_end.y) };
        Point bottom_right = Point{ std::max(m_start.x, m_end.x), std::min(m_start.y, m_end.y) };
        return std::make_pair(top_left, bottom_right);
    }

    bool CollidesPoint(Point p) override {
        return BetweenPoints(m_start, m_end, p);
    }

    void PrintInfo(std::ostream& os) override {
        os << "LineSegment( Start( "
            << m_start
            << " ), End( "
            << m_end
            << " ) )" << std::endl;
    }

private:
    Point m_start;
    Point m_end;
};

class Multiline : IGeometryObject {
public:
    Multiline(std::initializer_list<Point> list)
        : m_points(list)
    {
        assert(list.size() >= 2);
    }

    Point GetCenter() override {
        auto bounds = GetBounds();
        return Point{ (bounds.first.x + bounds.second.x) / 2, (bounds.first.y + bounds.second.y) / 2 };
    }

    std::pair<Point, Point> GetBounds() override {
        Point top_left = m_points.front();
        Point bottom_right = top_left;

        for (const Point& p : m_points) {
            top_left = Point{ std::min(top_left.x, p.x), std::max(top_left.y, p.y) };
            bottom_right = Point{ std::max(bottom_right.x, p.x), std::min(bottom_right.y, p.y) };
        }
        return std::make_pair(top_left, bottom_right);
    }

    bool CollidesPoint(Point p) override {
        auto start_it = m_points.cbegin();
        auto end_it = m_points.cbegin();
        ++end_it;
        for (; end_it != m_points.cend(); ++start_it, ++end_it) {
            bool collides = BetweenPoints(*start_it, *end_it, p);
            if (collides) return true;
        }
        return false;
    }

    void PrintInfo(std::ostream& os) override {
        os << "Multiline( ";
        os << "Points( ";

        for (unsigned int i = 0; i < m_points.size(); ++i) {
            os << "(" << m_points.at(i) << ")";
            if (i != m_points.size() - 1) os << ",";
            os << " ";
        }

        os << ") )" << std::endl;
    }

private:
    std::vector<Point> m_points;
};

int main() {
    {
        LineSegment ls(Point{ 1, 4 }, Point{ 7, -1 });
        std::cout << "Object:" << std::endl;
        ls.PrintInfo(std::cout);
        auto bounds = ls.GetBounds();
        std::cout << "Bounds: (" << bounds.first << "), (" << bounds.second << ")" << std::endl;
        std::cout << "Center: (" << ls.GetCenter() << ")" << std::endl;

        Point a{ 4, 1.5 };
        std::cout << "CollidesPoint(" << a << ") = " << ls.CollidesPoint(a) << std::endl;
        Point b{ 4, 0 };
        std::cout << "CollidesPoint(" << b << ") = " << ls.CollidesPoint(b) << std::endl;
    }
    std::cout << std::endl << std::endl;
    {
        Multiline ml = {
            Point{0, 0},
            Point{5, 0},
            Point{5, -2},
            Point{0, -5},
        };

        std::cout << "Object:" << std::endl;
        ml.PrintInfo(std::cout);
        auto bounds = ml.GetBounds();
        std::cout << "Bounds: (" << bounds.first << "), (" << bounds.second << ")" << std::endl;
        std::cout << "Center: (" << ml.GetCenter() << ")" << std::endl;

        Point a{ 4, 1.5 };
        std::cout << "CollidesPoint(" << a << ") = " << ml.CollidesPoint(a) << std::endl;
        Point b{ 4, 0 };
        std::cout << "CollidesPoint(" << b << ") = " << ml.CollidesPoint(b) << std::endl;
    }
    return 0;
}