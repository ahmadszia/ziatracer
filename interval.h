
#pragma once

class interval {
    public:
        double min, max;
        interval() : min(-infinity), max(+infinity) {}

        interval(double min, double max) : min(min), max(max) {}

        bool contains(double x) const {
            return x >= min && x <= max; 
        }
        bool surrounds(double x) const {
            return x > min && x < max;
        }

        double size() const {
            return max - min;
        }

        double clamp(double x) const {
            if (x < min) return min;
            if (x > max) return max;
            return x;
        }


        static const interval empty, universe; //static tells that they belong to the class,
        //not the objects
        //const ensures that it is immutable

        //static isd sthing that is referred to by all other objects of that class and can be modified


    };


    //since the empty and universe are static, they are accessed through the class
    const interval interval::empty = interval(+infinity, -infinity);
    const interval interval::universe = interval(-infinity, +infinity);
    //initalize here