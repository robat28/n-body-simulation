#include "nbody/Phase_2.hpp"

int main(int argc, char **argv) {
    double dt = 300;
    double vs = 200;
    double t_end = 6000000;
    std::string file = "../Phase_2/20000.csv";
    int algorithm_type = 1;
    double theta = 1.2;
    // this for loop saves the CLI parameters in the respective variables
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0) {
            i++;
            file = argv[i];
            file = "../Phase_1/" + file;
        } else if (strcmp(argv[i], "--dt") == 0) {
            i++;
            dt = std::stod(argv[i]);
        } else if (strcmp(argv[i], "--t_end") == 0) {
            i++;
            t_end = std::stod(argv[i]);
        } else if (strcmp(argv[i], "--vs") == 0) {
            i++;
            vs = std::stod(argv[i]);
        } else if (strcmp(argv[i], "--algorithm_type") == 0) {
            i++;
            algorithm_type = std::stoi(argv[i]);
        } else if (strcmp(argv[i], "--theta") == 0) {
            i++;
            theta = std::stod(argv[i]);
        }
    }

    int length = nbody::numberOfElementsInArray(file);
    nbody::POINT data[length];
    nbody::readCSVtoArray(data, file);
    nbody::adjustTotalVelocity(data, length);
    std::filesystem::create_directory("./time_series");

    if (algorithm_type == 0) {
        nbody::calculateAcceleration(data, length);
        nbody::printVTP(data, 0, length);
        int counter = 0;
        int time = 0;
        while (time < t_end) {
            nbody::leapFrog(data, dt, length);
            time += dt;
            counter++;
            if (counter == vs) {
                nbody::printVTP(data, time / (dt * vs), length);
                counter = 0;
            }
        }
        nbody::printPVD(dt, time / (dt * vs));
        nbody::printCSV(data, length);
        return 0;
    }

    if (algorithm_type == 1) {
        double edge = nbody::getEdgeSize(data, length);
        nbody::calculateAccelerationBH(data, length, theta);
        nbody::printVTP(data, 0, length);
        int counter = 0;
        double time = 0;
        int timestep = 1;
        while (time < t_end) {
            nbody::leapFrogBH(data, dt, length, theta);
            time += dt;
            counter++;
            if (counter == vs) {
                nbody::printVTPBH(data, timestep, length, theta);
                timestep++;
                counter = 0;
            }
        }
        nbody::printPVD(dt, time / (dt * vs));
        nbody::printCSV(data, length);
        return 0;
    }

    return 0;
}
