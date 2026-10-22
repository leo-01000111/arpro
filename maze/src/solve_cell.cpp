#include <a_star.h>
#include <maze.h>
#include <vector>

using namespace std;
using namespace ecn;

// a node is a x-y position, we move from 1 each time
class Position : public Point
{
public:
    // constructor from coordinates
    Position(int _x, int _y) : Point(_x, _y) {}

    // constructor from base ecn::Point
    Position(ecn::Point p) : Point(p.x, p.y) {}

    int distToPrevious() const
    {
        // in cell-based motion, the distance to the previous node is always 1
        return 1;
    }

    std::vector<Position> neighboors() const
    {
        // this method should return  all positions reachable from this one
        std::vector<Position> generated;

        // TODO add free reachable positions from this point
        Position L_nbr(x-1, y);
        Position R_nbr(x+1, y);
        Position T_nbr(x, y-1);
        Position B_nbr(x, y+1);

        bool L, R, T, B;
        L = true;
        R = true;
        T = true;
        B = true;
        //left nbr check
        if (!maze.isFree(L_nbr))
            L = false;
        //right nbr check
        if (!maze.isFree(R_nbr))
            R = false;
        //top nbr check
        if (!maze.isFree(T_nbr))
            T = false;
        //bottom nbr check
        if (!maze.isFree(B_nbr))
            B = false;

        if (L)
            generated.push_back(L_nbr);
        if (R)
            generated.push_back(R_nbr);
        if (T)
            generated.push_back(T_nbr);
        if (B)
            generated.push_back(B_nbr);

        return generated;
    }
};



int main( int argc, char **argv )
{
    // load file
    // let Point know about this maze
    Position::maze.load(argc, argv);

    // initial and goal positions as Position's
    Position start = Position::maze.start(),
             goal = Position::maze.end();

    // call A* algorithm
    ecn::Astar(start, goal);

    // save final image
    Position::maze.saveSolution("cell");
    cv::waitKey(0);

}
