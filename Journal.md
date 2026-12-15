# Day 0 
we need a 3x3 vector and necessary operations.
so i built a struct that would hold all the necessary operations (including unary operators)

# day 1 
need to add more operation functions
this will include all the necessary operations, including:
- outputting a vector to the output stream
- adding/sub/div/multiply vectors
- dot product
- cross product
- unit vector
i will eventually add more operations down the line including angles and distances between two vectors and so on
anything that is not related to the properties of one vector is considered a utility function and does not belong in the struct
also i am considering switching to classes instead of structs since based on my knowledge the only difference between them now is everything in struct is a public scope. idk lets see

another thing would be optimizing utility functions and knowing when to have parameters as constants, references and returning address and whatnot. will have to look into that soon.

i probably should use inline functions as this would would be faster than whatever calling the stack does
# day 2
## addressing colors
what would be a neat way to store the colors? 
our vec3 struct will serve as the swiss army knife and act as a data type that not only stores points, lines but also can store colors. x will store the amount of r, y will store the amount of g, and z the amount of blue.
### how will we store this? 
so the vec3 double will store a decimal value between 0 and 1. then map that to values between 0 and 255
im assuming i will be stuck with outputting a ppm image for the rest of my life


how and where do we write this on the screen? let's see
