#include <a_star.h>
#include <maze.h>
#include <vector>

using namespace std;
using namespace ecn;




// a node is a x-y position, we move from 1 each time
class Position : public Point
{
    int distance;
public:
    // constructor from coordinates
    Position(int _x, int _y) : Point(_x, _y) {}

    // constructor from base ecn::Point
    Position(ecn::Point p) : Point(p.x, p.y) {}

    // constructor from distance
    Position(int _x, int _y, int _distance) : Point(_x, _y)
    {
        distance = _distance;
    }
    int distToPrevious() const
    {
        // in cell-based motion, the distance to the previous node is always 1
        return distance;
    }

    //utility function
    bool is_corridor(int _x, int _y) const
    {
        Point L_nbr(_x-1, _y);
        Point R_nbr(_x+1, _y);
        Point T_nbr(_x, _y-1);
        Point B_nbr(_x, _y+1);
        int counter = 0;
        if (maze.isFree(L_nbr))
            counter++;
        if (maze.isFree(R_nbr))
            counter++;
        if (maze.isFree(T_nbr))
            counter++;
        if (maze.isFree(B_nbr))
            counter++;
        if (counter == 2)
            return true;

        return false;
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

        int tooFarBro = max(maze.width(), maze.height());

        auto xx=x;
        auto yy=y;
        //LEFT
        for(int i=1; i<tooFarBro; i++)
        {
            if (!L)
                break;
            auto xxL = xx-i;
            auto xxLL = xxL - 1;
            Position eval(xxL, yy, i);
            Position wall(xxLL, yy);
            if(!is_corridor(eval.x, eval.y))
            {
                generated.push_back(eval);
                break;
            }
            if(!maze.isFree(wall))
            {
                int where = 0;
                Position up(eval.x, eval.y-1);
                Position down(eval.x, eval.y+1);
                if(maze.isFree(up))
                    where = +1;
                if(maze.isFree(down))
                    where = -1;


            }


        }
        //RIGHT
        for(int i=1; i<tooFarBro; i++)
        {
            if (!R)
                break;
            auto xxR = xx+i;
            auto xxRR = xxR + 1;
            Position eval(xxR, yy, i);
            Position wall(xxRR, yy);
            if(!is_corridor(eval.x, eval.y))
            {
                generated.push_back(eval);
                break;
            }
            if(!maze.isFree(wall))
            {
                generated.push_back(eval);
                break;
            }

        }
        //TOP
        for(int i=1; i<tooFarBro; i++)
        {
            if (!T)
                break;
            auto yyT = yy-i;
            auto yyTT = yyT - 1;
            Position eval(xx, yyT, i);
            Position wall(xx, yyTT);
            if(!is_corridor(eval.x, eval.y))
            {
                generated.push_back(eval);
                break;
            }
            if(!maze.isFree(wall))
            {
                generated.push_back(eval);
                break;
            }

        }
        //BOTTOM
        for(int i=1; i<tooFarBro; i++)
        {
            if (!B)
                break;
            auto yyB = yy+i;
            auto yyBB = yyB + 1;
            Position eval(xx, yyB, i);
            Position wall(xx, yyBB);
            if(!is_corridor(eval.x, eval.y))
            {
                generated.push_back(eval);
                break;
            }
            if(!maze.isFree(wall))
            {
                generated.push_back(eval);
                break;
            }

        }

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
