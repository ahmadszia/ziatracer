#pragma once

#include <cstdint>

class camera {
    public:

        //will be following right handed coordinate system
        //i.e. going away from the viewport results in a more negative value for z
        //aka the +z axis is facing towards me and -z axis is facing towards the viewport
        double aspect_ratio = 16.0/9.0;
        int image_width = 400;
        int sample_per_pixel = 10;
        int max_depth = 10; //10 bounces and give up
        double vfov = 90;

        point3 lookfrom = point3(0, 0, 0);
        point3 lookat = point3(0, 0, -1);
        vec3 vup = vec3(0, 1, 0);

        double defocus_angle = 0; //variation of angle in disk
        double focus_dist = 10;

        void render_frame(const hittable_list& world, uint32_t* pixels) {
            init();

            for (int j = 0; j < image_height; j++) {
                for (int i = 0; i < image_width; i++) {
                    color pixel_color = color(0, 0, 0);
                    for (int sample = 0; sample < sample_per_pixel; sample++) {
                        ray r = generate_ray(i, j);
                        pixel_color += ray_color(r, max_depth, world);
                    }
                    pixel_color *= pixel_sample_scale;

                    auto r = int(256 * interval(0.0, 0.999).clamp(linear_to_gamma(pixel_color.x())));
                    auto g = int(256 * interval(0.0, 0.999).clamp(linear_to_gamma(pixel_color.y())));
                    auto b = int(256 * interval(0.0, 0.999).clamp(linear_to_gamma(pixel_color.z())));
                    pixels[j * image_width + i] = (uint32_t(r) << 16)
                                                | (uint32_t(g) << 8)
                                                | uint32_t(b);
                }
            }
        }

        void render(const hittable_list& world) {
            init();

            cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";
            for (int j = 0; j < image_height; j++) {
                for (int i = 0; i < image_width; i++) {
                    color pixel_color = color(0, 0, 0);
                    for (int sample = 0; sample < sample_per_pixel; sample++) {
                        ray r = generate_ray(i, j);
                        pixel_color += ray_color(r, max_depth, world);
                    }
                    pixel_color *= pixel_sample_scale;
                    write_color(cout, pixel_color);
                };
            };
            clog << "DONE\n";
        }

    private:

        int image_height;
        double viewport_width;
        double viewport_height;
        point3 camera_center;
        vec3 viewport_u;
        vec3 viewport_v;
        point3 viewport_upper_left;
        vec3 pixel_delta_u;
        vec3 pixel_delta_v;
        point3 pixel00_loc;
        double pixel_sample_scale;
        vec3 u, v, w;

        vec3 defocus_disk_u;
        vec3 defocus_disk_v;



        void init() {

            pixel_sample_scale = 1.0 / sample_per_pixel;
            image_height = (double) image_width / aspect_ratio;
            auto theta = degrees_to_radians(vfov);

            // focal_length = (lookfrom - lookat).length();
            auto h = std::tan(theta / 2.0);
            viewport_height = 2 * h * focus_dist;
            viewport_width = viewport_height * ((double) image_width / image_height);
            camera_center = lookfrom;

            w = unit_vector(lookfrom - lookat);
            u = unit_vector(cross(w, vup));
            v = cross(u, w);
                                   

            viewport_u = viewport_width * u;
            viewport_v = viewport_height * -v;

            viewport_upper_left = camera_center
                                - (focus_dist * w)
                                - viewport_u/2.0
                                - viewport_v/2.0;

            pixel_delta_u = viewport_u / image_width;
            pixel_delta_v = viewport_v / image_height;

            pixel00_loc =
                viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

            auto defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2));
            defocus_disk_u = u * defocus_radius;
            defocus_disk_v = v * defocus_radius;
        }

        color ray_color(const ray& r, int depth, const hittable_list &world) {

            if (depth <= 0) return color(0, 0, 0);
            hit_record rec;

            if (world.hit(r, interval(0.001, infinity), rec)) {
                // vec3 direction = random_on_hemisphere(rec.normal);
                ray scattered;
                color attenuation;
                if (rec.mat->scatter(r, rec, attenuation, scattered))
                    return attenuation * ray_color(scattered, depth - 1, world);
                return color(0, 0, 0);
            }
            auto unit_direction = unit_vector(r.direction());
            //the unit vector will have a y value between -1 and 1
            //will have to get a vector between 0.0 and 1.0 for all the vectors in the range
            auto a = 0.5 * (unit_direction.y() + 1.0); //noting the progress in y axis
            //will be blending from a white to a blue
            auto starting_color = color(1.0, 1.0, 1.0);
            auto ending_color = color(0.5, 0.7, 1.0);
            return starting_color + a * (ending_color - starting_color);
        }

        ray generate_ray(int i, int j) {
            //generate a ray in this radius with approximate coord
                auto pixel_center = pixel00_loc + i * pixel_delta_u + j * pixel_delta_v;
                double randomness_radius_u = pixel_delta_u.x() / 2.0;
                double randomness_radius_v = pixel_delta_v.y() / 2.0;

                // double randomness_radius_u = 0.005;
                // double randomness_radius_v = 0.005;
                //a random pixel in the region
                
                auto ray_origin = (defocus_angle <= 0) ? camera_center : defocus_disk_sample();

                vec3 random_delta = vec3(random_double(-randomness_radius_u, randomness_radius_u), random_double(-randomness_radius_v, randomness_radius_v), 0);
                return make_ray(ray_origin, pixel_center + random_delta);
        }
        point3 defocus_disk_sample() const {
            // Returns a random point in the camera defocus disk.
            auto p = random_in_unit_disk();
            return camera_center + (p[0] * defocus_disk_u) + (p[1] * defocus_disk_v);
    }
};