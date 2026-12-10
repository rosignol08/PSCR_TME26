#pragma once
#include "Queue.h"
#include <vector>
#include <thread>


#include "Scene.h"
#include "Image.h"
#include "Ray.h"


namespace pr {

class Job {
public:
	virtual void run () = 0;
	virtual ~Job() {};
};

class PixelJob : public Job {
	int x;
    int y;
    const Scene& scene;
    Image& img;
    const Scene::screen_t& screen;

	public:
    PixelJob(int x, int y, const Scene& scene, Image& img, const Scene::screen_t& screen)
        : x(x), y(y), scene(scene), img(img), screen(screen) {}

    void run() override {
        auto& screenPoint = screen[y][x];
        Ray ray(scene.getCameraPos(), screenPoint);
        int targetSphere = scene.findClosestInter(ray);
        if (targetSphere != -1) {
            const Sphere& obj = scene.getObject(targetSphere);
            Color finalcolor = scene.computeColor(obj, ray);
            img.pixel(x, y) = finalcolor;
        }
    }
};
class LineJob : public Job {
    int y;//que la ligne
    const Scene& scene;
    Image& img;
    const Scene::screen_t& screen;
	public:
    LineJob(int y, const Scene& scene, Image& img, const Scene::screen_t& screen)
        : y(y), scene(scene), img(img), screen(screen) {}

    void run() override {
		for(int x = 0; x < scene.getWidth(); ++x){

			auto& screenPoint = screen[y][x];
			Ray ray(scene.getCameraPos(), screenPoint);
			int targetSphere = scene.findClosestInter(ray);
			if (targetSphere != -1) {
				const Sphere& obj = scene.getObject(targetSphere);
				Color finalcolor = scene.computeColor(obj, ray);
				img.pixel(x, y) = finalcolor;
			}
		}
    }
};
}
// Job concret : exemple

/**
class SleepJob : public Job {
	int calcul (int v) {
		std::cout << "Computing for arg =" << v << std::endl;
		// traiter un gros calcul
		this_thread::sleep_for(1s);
		int ret = v % 255;
		std::cout << "Obtained for arg =" << arg <<  " result " << ret << std::endl;
		return ret;
	}
	int arg;
	int * ret;
public :
	SleepJob(int arg, int * ret) : arg(arg), ret(ret) {}
	void run () {
		* ret = calcul(arg);
	}
	~SleepJob(){}
};
*/


