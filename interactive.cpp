#include "rt.h"

#include "hittable.h"
#include "hittable_list.h"
#include "material.h"
#include "sphere.h"
#include "camera.h"

#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <X11/Xutil.h>

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <vector>

namespace {

constexpr int render_width = 320;
constexpr int render_height = 180;

hittable_list build_world() {
    hittable_list world;

    auto ground = make_shared<lambertian>(color(0.32, 0.31, 0.28));
    auto glass = make_shared<dielectric>(1.50);
    auto crystal = make_shared<dielectric>(1.70);
    auto hollow_glass = make_shared<dielectric>(1.50);
    auto gold = make_shared<metal>(color(0.83, 0.68, 0.35), 0.12);
    auto copper = make_shared<metal>(color(0.72, 0.42, 0.25), 0.28);
    auto chrome = make_shared<metal>(color(0.78, 0.82, 0.88), 0.03);
    auto brushed_steel = make_shared<metal>(color(0.55, 0.58, 0.62), 0.42);
    auto blue = make_shared<lambertian>(color(0.08, 0.22, 0.62));
    auto red = make_shared<lambertian>(color(0.68, 0.10, 0.08));

    world.add(make_shared<sphere>(point3(0.0, -100.5, -1.0), 100.0, ground));
    world.add(make_shared<sphere>(point3(-2.25, 0.75, -2.0), 0.75, gold));
    world.add(make_shared<sphere>(point3(-0.85, 0.78, -2.2), 0.78, glass));
    world.add(make_shared<sphere>(point3(0.75, 0.82, -2.35), 0.82, chrome));
    world.add(make_shared<sphere>(point3(2.15, 0.65, -2.15), 0.65, copper));
    world.add(make_shared<sphere>(point3(-1.65, 0.48, 0.15), 0.48, crystal));
    world.add(make_shared<sphere>(point3(0.05, 0.52, -0.10), 0.52, brushed_steel));
    world.add(make_shared<sphere>(point3(1.55, 0.42, 0.05), 0.42, blue));
    world.add(make_shared<sphere>(point3(2.55, 0.32, 0.35), 0.32, red));
    world.add(make_shared<sphere>(point3(-0.15, 0.72, -4.35), 0.72, hollow_glass));
    world.add(make_shared<sphere>(point3(-0.15, 0.72, -4.35), -0.60, hollow_glass));
    world.add(make_shared<sphere>(point3(-2.70, 0.23, -4.15), 0.23, chrome));
    world.add(make_shared<sphere>(point3(-2.10, 0.18, -4.55), 0.18, red));
    world.add(make_shared<sphere>(point3(1.15, 0.22, -4.85), 0.22, gold));
    world.add(make_shared<sphere>(point3(2.15, 0.16, -5.35), 0.16, blue));
    world.add(make_shared<sphere>(point3(3.05, 0.13, -5.75), 0.13, copper));
    return world;
}

} // namespace

int main() {
    Display* display = XOpenDisplay(nullptr);
    if (!display) {
        std::cerr << "Could not open X11 display.\n";
        return EXIT_FAILURE;
    }

    int screen = DefaultScreen(display);
    Window window = XCreateSimpleWindow(
        display, RootWindow(display, screen), 100, 100,
        render_width, render_height, 0,
        BlackPixel(display, screen), BlackPixel(display, screen)
    );
    XStoreName(display, window, "ziatracer interactive");
    XSelectInput(
        display, window,
        ExposureMask | KeyPressMask | KeyReleaseMask | PointerMotionMask
        | ButtonPressMask | StructureNotifyMask
    );
    XMapWindow(display, window);

    std::vector<uint32_t> pixels(render_width * render_height);
    auto* image_data = static_cast<char*>(
        std::calloc(render_width * render_height * 4, sizeof(char))
    );
    XImage* image = XCreateImage(
        display, DefaultVisual(display, screen), DefaultDepth(display, screen),
        ZPixmap, 0, image_data, render_width, render_height, 32, 0
    );
    if (!image) {
        std::cerr << "Could not create X11 image.\n";
        XCloseDisplay(display);
        return EXIT_FAILURE;
    }

    camera cam;
    cam.image_width = render_width;
    cam.aspect_ratio = double(render_width) / render_height;
    cam.sample_per_pixel = 1;
    cam.max_depth = 8;
    cam.vfov = 38;
    cam.lookfrom = point3(0.0, 2.6, 6.2);
    cam.lookat = point3(0.0, 0.45, -2.0);
    cam.defocus_angle = 0;
    cam.focus_dist = 8.5;

    auto world = build_world();
    bool keys[4] = {};
    bool running = true;
    bool pointer_initialized = false;
    int last_x = render_width / 2;
    int last_y = render_height / 2;
    double yaw = 0.0;
    double pitch = -0.10;
    double last_time = std::chrono::duration<double>(
        std::chrono::steady_clock::now().time_since_epoch()
    ).count();

    XGrabPointer(
        display, window, True, PointerMotionMask | ButtonPressMask,
        GrabModeAsync, GrabModeAsync, window, None, CurrentTime
    );

    while (running) {
        while (XPending(display)) {
            XEvent event;
            XNextEvent(display, &event);

            if (event.type == KeyPress) {
                KeySym key = XLookupKeysym(&event.xkey, 0);
                if (key == XK_Escape) {
                    running = false;
                    break;
                }
                if (key == XK_w) keys[0] = true;
                if (key == XK_a) keys[1] = true;
                if (key == XK_s) keys[2] = true;
                if (key == XK_d) keys[3] = true;
            } else if (event.type == KeyRelease) {
                KeySym key = XLookupKeysym(&event.xkey, 0);
                if (key == XK_w) keys[0] = false;
                if (key == XK_a) keys[1] = false;
                if (key == XK_s) keys[2] = false;
                if (key == XK_d) keys[3] = false;
            } else if (event.type == MotionNotify) {
                if (!pointer_initialized) {
                    pointer_initialized = true;
                } else {
                    int dx = event.xmotion.x - last_x;
                    int dy = event.xmotion.y - last_y;
                    yaw += dx * 0.003;
                    pitch -= dy * 0.003;
                    pitch = std::max(-1.4, std::min(1.4, pitch));
                }
                last_x = render_width / 2;
                last_y = render_height / 2;
                XWarpPointer(display, None, window, 0, 0, 0, 0, last_x, last_y);
            } else if (event.type == DestroyNotify) {
                running = false;
            }
        }

        if (!running) break;

        auto now = std::chrono::steady_clock::now();
        double current_time = std::chrono::duration<double>(now.time_since_epoch()).count();
        double delta = std::max(0.0, std::min(0.1, current_time - last_time));
        last_time = current_time;

        vec3 forward(
            std::sin(yaw) * std::cos(pitch),
            std::sin(pitch),
            -std::cos(yaw) * std::cos(pitch)
        );
        forward = unit_vector(forward);
        vec3 right = unit_vector(cross(forward, vec3(0, 1, 0)));
        vec3 movement(0, 0, 0);
        if (keys[0]) movement += forward;
        if (keys[1]) movement = movement - right;
        if (keys[2]) movement = movement - forward;
        if (keys[3]) movement += right;
        if (movement.length_squared() > 0) {
            movement = unit_vector(movement);
            cam.lookfrom += movement * (3.0 * delta);
        }
        cam.lookat = cam.lookfrom + forward;

        cam.render_frame(world, pixels.data());
        for (int y = 0; y < render_height; y++) {
            for (int x = 0; x < render_width; x++) {
                XPutPixel(image, x, y, pixels[y * render_width + x]);
            }
        }
        XPutImage(display, window, DefaultGC(display, screen), image,
                  0, 0, 0, 0, render_width, render_height);
        XFlush(display);
    }

    XUngrabPointer(display, CurrentTime);
    XDestroyImage(image);
    XCloseDisplay(display);
    return EXIT_SUCCESS;
}
