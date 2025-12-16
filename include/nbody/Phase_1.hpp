#pragma once
#include <array>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

namespace nbody {

typedef struct point {
    double id;
    double mass;
    double r[3];
    double v[3];
    double a[3];
} POINT;

constexpr double YEAR_IN_SECONDS = 31557600;
constexpr double SUN_MASS_IN_KG = 1.988435e30;
constexpr double PARSEC_IN_METERS = 3.08567758129e16;
constexpr double G =
    6.67428e-11 * ((SUN_MASS_IN_KG * YEAR_IN_SECONDS * YEAR_IN_SECONDS) /
                   (PARSEC_IN_METERS * PARSEC_IN_METERS * PARSEC_IN_METERS));

/**
 * @brief Calculates the number of rows of the CSV-file. That equals the number
 * of particles in the simulation.
 * @param inputFile A file.csv in the right format for this simulation.
 * @return int The number of particles in the CSV file.
 */
int numberOfElementsInArray(std::string inputFile) {
    int rows = 0;
    std::fstream file(inputFile);
    std::string line, word;
    while (getline(file, line)) {
        rows++;
    }
    return rows - 1;
}

/**
 * @brief Reads a file.csv in the right format and saves the elements in a
 * struct point which equals the particle with all its atributes. These also get
 * saved in the array you had to put in.
 * @param data An empty array with exact size of numberOfElementsInArray.
 * @param inputFile A file.csv in the right format for this simulation.
 */
void readCSVtoArray(POINT *data, std::string inputFile) {
    int i = 0;
    std::fstream file(inputFile);
    std::string line, word;
    if (file.is_open()) {
        getline(file, line);
        while (getline(file, line)) {
            std::stringstream str(line);
            getline(str, word, ',');
            data[i].id = std::stod(word);
            getline(str, word, ',');
            data[i].mass = std::stod(word);
            getline(str, word, ',');
            data[i].r[0] = std::stod(word);
            getline(str, word, ',');
            data[i].r[1] = std::stod(word);
            getline(str, word, ',');
            data[i].r[2] = std::stod(word);
            getline(str, word, ',');
            data[i].v[0] = std::stod(word);
            getline(str, word, ',');
            data[i].v[1] = std::stod(word);
            getline(str, word, ',');
            data[i].v[2] = std::stod(word);
            data[i].a[0] = 0;
            data[i].a[1] = 0;
            data[i].a[2] = 0;
            i++;
        }
    }
    file.close();
}

/**
 * @brief Calculates the kinetic energy by adding the kinetic energies of all
 * particles and half it. Kinetic energy is calculated by multipling the mass of
 * the particle with the velocity.
 * @param data An array which already read the CSV-file and saves POINT's.
 * @param length The size of the array.
 * @return double The value of the kinetic energy.
 */
double kineticEnergy(POINT *data, int length) {
    double kineticEnergy = 0;
    for (int particle = 0; particle < length; particle++) {
        kineticEnergy +=
            data[particle].mass * (data[particle].v[0] * data[particle].v[0] +
                                   data[particle].v[1] * data[particle].v[1] +
                                   data[particle].v[2] * data[particle].v[2]);
    }
    kineticEnergy *= 0.5;
    return kineticEnergy;
}

/**
 * @brief Calculates the potential energy of the particles by adding the
 * potential energies of all particles and multiply it with the gravitational
 * constant negated. Potential energy is calculated by multipling the mass of
 * two patricles and dividing it with the distance.
 * @param data An array which already read the CSV-file and saves POINT's.
 * @param length The size of the array.
 * @return double The value of the potential energy.
 */
double potentialEnergy(POINT *data, int length) {
    double potentialEnergy = 0.;
    double distance = 0.;
    for (int particleA = 0; particleA < length; particleA++) {
        for (int particleB = particleA + 1; particleB < length; particleB++) {
            if (particleA < particleB) {
                distance =
                    sqrt((data[particleA].r[0] - data[particleB].r[0]) *
                             (data[particleA].r[0] - data[particleB].r[0]) +
                         (data[particleA].r[1] - data[particleB].r[1]) *
                             (data[particleA].r[1] - data[particleB].r[1]) +
                         (data[particleA].r[2] - data[particleB].r[2]) *
                             (data[particleA].r[2] - data[particleB].r[2]));
                potentialEnergy +=
                    (data[particleA].mass * data[particleB].mass) / distance;
            }
        }
    }
    potentialEnergy *= -G;
    return potentialEnergy;
}

/**
 * @brief Calculates the relation between twice the kinetic and potential
 * energy. This coefficient indicates the stability of the system, when the
 * value is close to 1 the system is stable if it varies largely in either
 * direction it is not.
 * @param data An array which already read the CSV-file and saves POINT's.
 * @param length The size of the array.
 * @return double If everything is done right a value in the range of 1.
 */
double calculateVirialEquilibrium(POINT *data, int length) {
    return (-2 * kineticEnergy(data, length) / potentialEnergy(data, length));
}

/**
 * @brief Adjusts the velocity of each particle by computing the total velocity
 * of the System and subtracting it from the velocity of each particle because
 * the galaxy is moving in space and also spinning around its center.
 * @param data An array which already read the CSV-file and saves POINT's.
 * @param length The size of the array.
 */
void adjustTotalVelocity(POINT *data, int length) {
    double totalVelocity[3] = {
        0.,
        0.,
        0.,
    };
    double totalMass = 0.;
    for (int i = 0; i < length; i++) {
        totalMass += data[i].mass;
    }
    for (int particle = 0; particle < length; particle++) {
        totalVelocity[0] += data[particle].v[0] * data[particle].mass;
        totalVelocity[1] += data[particle].v[1] * data[particle].mass;
        totalVelocity[2] += data[particle].v[2] * data[particle].mass;
    }
    totalVelocity[0] /= totalMass;
    totalVelocity[1] /= totalMass;
    totalVelocity[2] /= totalMass;
    for (int i = 0; i < length; i++) {
        data[i].v[0] -= totalVelocity[0];
        data[i].v[1] -= totalVelocity[1];
        data[i].v[2] -= totalVelocity[2];
    }
}

/**
 * @brief This function calculates the acceleration of the particles
 * given the current state of the system.
 * @param data An array which already read the CSV-file and saves POINT's.
 * @param length The size of the array.
 */
void calculateAcceleration(POINT *data, int length) {
    double epsilonSq = 0.01;
    double distance = 0.;
    double ax, ay, az;
    for (int i = 0; i < length; i++) {
        data[i].a[0] = 0.;
        data[i].a[1] = 0.;
        data[i].a[2] = 0.;
    }

    for (int particleA = 0; particleA < length; particleA++) {
        for (int particleB = particleA + 1; particleB < length; particleB++) {
            distance = (data[particleA].r[0] - data[particleB].r[0]) *
                           (data[particleA].r[0] - data[particleB].r[0]) +
                       (data[particleA].r[1] - data[particleB].r[1]) *
                           (data[particleA].r[1] - data[particleB].r[1]) +
                       (data[particleA].r[2] - data[particleB].r[2]) *
                           (data[particleA].r[2] - data[particleB].r[2]);
            distance = sqrt(distance + epsilonSq);
            distance = distance * distance * distance;
            ax = G * (data[particleB].r[0] - data[particleA].r[0]) / distance;
            ay = G * (data[particleB].r[1] - data[particleA].r[1]) / distance;
            az = G * (data[particleB].r[2] - data[particleA].r[2]) / distance;
            data[particleA].a[0] += ax * data[particleB].mass;
            data[particleA].a[1] += ay * data[particleB].mass;
            data[particleA].a[2] += az * data[particleB].mass;
            data[particleB].a[0] += -ax * data[particleA].mass;
            data[particleB].a[1] += -ay * data[particleA].mass;
            data[particleB].a[2] += -az * data[particleA].mass;
        }
    }
}

/**
 * @brief This function updates the values of the position velocitiy and
 * acceleration, of the particles in the system after one time unit dt has
 * passed.
 * @param data An array which already read the CSV-file and saves POINT's.
 * @param dt
 * @param length The size of the array.
 */
void leapFrog(POINT *data, double dt, int length) {
    dt *= 0.5;
    // calculate v at t + 0.5 dt
    for (int particle = 0; particle < length; particle++) {
        data[particle].v[0] += data[particle].a[0] * dt;
        data[particle].v[1] += data[particle].a[1] * dt;
        data[particle].v[2] += data[particle].a[2] * dt;
    }
    // calculate r at t + 0.5 dt
    for (int particle = 0; particle < length; particle++) {
        data[particle].r[0] += data[particle].v[0] * dt;
        data[particle].r[1] += data[particle].v[1] * dt;
        data[particle].r[2] += data[particle].v[2] * dt;
    }
    // calculate r at t + dt
    for (int particle = 0; particle < length; particle++) {
        data[particle].r[0] += data[particle].v[0] * dt;
        data[particle].r[1] += data[particle].v[1] * dt;
        data[particle].r[2] += data[particle].v[2] * dt;
    }
    // calculate a at t + dt
    calculateAcceleration(data, length);
    // calculate v at t + dt
    for (int particle = 0; particle < length; particle++) {
        data[particle].v[0] += data[particle].a[0] * dt;
        data[particle].v[1] += data[particle].a[1] * dt;
        data[particle].v[2] += data[particle].a[2] * dt;
    }
}

/**
 * @brief Creates a file.vtp which contains the position, mass, velocity,
 * acceleration of each particle and the kinetic-, potential- and total energy
 * of the Galaxy. Also it contains the offsets and connectivity needed for
 * Paraview for compiling.
 * @param data An array which already read the CSV-file and saves POINT's.
 * @param timeStep
 * @param length The size of the array.
 */
void printVTP(POINT *data, int timeStep, int length) {
    double kE = kineticEnergy(data, length);
    double pE = potentialEnergy(data, length);

    std::ofstream outfile("time_series/sim." + std::to_string(timeStep) +
                          ".vtp");
    outfile << "<?xml version=\"1.0\"?>" << std::endl;
    outfile << "<VTKFile type=\"PolyData\" version=\"0.1\" "
               "byte_order=\"LittleEndian\" header_type=\"UInt64\">"
            << std::endl;
    outfile << "<PolyData>" << std::endl;
    outfile << "<Piece NumberOfPoints=\"" << length << "\" NumberOfVerts=\""
            << length << "\">" << std::endl;
    outfile << "<Points>" << std::endl;
    outfile << "<DataArray type=\"Float64\" Name=\"position\" "
               "NumberOfComponents=\"3\" format=\"ascii\">"
            << std::endl;
    for (int i = 0; i < length; i++) {
        outfile << data[i].r[0] << " " << data[i].r[1] << " " << data[i].r[2]
                << std::endl;
    }
    outfile << "</DataArray>" << std::endl;
    outfile << "</Points>" << std::endl;
    outfile << "<PointData>" << std::endl;
    outfile << "<DataArray type=\"Float64\" Name=\"mass\" "
               "NumberOfComponents=\"1\" format=\"ascii\">"
            << std::endl;
    for (int i = 0; i < length; i++) {
        outfile << data[i].mass << std::endl;
    }
    outfile << "</DataArray>" << std::endl;
    outfile << "<DataArray type=\"Float64\" Name=\"velocity\" "
               "NumberOfComponents=\"3\" format=\"ascii\">"
            << std::endl;
    for (int i = 0; i < length; i++) {
        outfile << data[i].v[0] << " " << data[i].v[1] << " " << data[i].v[2]
                << std::endl;
    }
    outfile << "</DataArray>" << std::endl;
    outfile << "<DataArray type=\"Float64\" Name=\"acceleration\" "
               "NumberOfComponents=\"3\" format=\"ascii\">"
            << std::endl;
    for (int i = 0; i < length; i++) {
        outfile << data[i].a[0] << " " << data[i].a[1] << " " << data[i].a[2]
                << std::endl;
    }
    outfile << "</DataArray>" << std::endl;
    outfile << "</PointData>" << std::endl;
    outfile << "<Verts>" << std::endl;
    outfile << "<DataArray type=\"Int64\" Name=\"offsets\">" << std::endl;
    for (int i = 0; i < length; i++) {
        outfile << (i + 1) << " ";
    }
    outfile << std::endl;
    outfile << "</DataArray>" << std::endl;
    outfile << "<DataArray type=\"Int64\" Name=\"connectivity\">" << std::endl;
    for (int i = 0; i < length; i++) {
        outfile << i << " ";
    }
    outfile << std::endl;
    outfile << "</DataArray>" << std::endl;
    outfile << "</Verts>" << std::endl;
    outfile << "</Piece>" << std::endl;
    outfile << "<FieldData>" << std::endl;
    outfile << "<DataArray type=\"Float64\" Name=\"kinetic energy\" "
               "NumberOfTuples=\"1\" format=\"ascii\">"
            << std::endl;
    outfile << kE << std::endl;
    outfile << "</DataArray>" << std::endl;
    outfile << "<DataArray type=\"Float64\" Name=\"potential energy\" "
               "NumberOfTuples=\"1\" format=\"ascii\">"
            << std::endl;
    outfile << pE << std::endl;
    outfile << "</DataArray>" << std::endl;
    outfile << "<DataArray type=\"Float64\" Name=\"total energy\" "
               "NumberOfTuples=\"1\" format=\"ascii\">"
            << std::endl;
    outfile << (kE + pE) << std::endl;
    outfile << "</DataArray>" << std::endl;
    outfile << "</FieldData>" << std::endl;
    outfile << "</PolyData>" << std::endl;
    outfile << "</VTKFile>" << std::endl;
    outfile.close();
}

/**
 * @brief Creates a file.pvd which contains a Collection with all simulation
 * steps that can be visualized. It also shows in which time step the simulation
 * data is.
 * @param dt
 * @param n
 */
void printPVD(double dt, double n) {
    std::ofstream outfile("simulation_data.pvd");
    outfile << "<?xml version=\"1.0\"?>" << std::endl;
    outfile
        << "<VTKFile type=\"Collection\" version=\"0.1\" "
           "byte_order=\"LittleEndian\" compressor=\"vtkZLibDataCompressor\">"
        << std::endl;
    outfile << "<Collection>" << std::endl;
    for (int i = 0; i <= n; i++) {
        outfile << "<DataSet timestep=\"" << dt * i
                << "\" group=\"\" part=\"0\" file=\"time_series/sim." << i
                << ".vtp\"/>" << std::endl;
    }
    outfile << "</Collection>" << std::endl;
    outfile << "</VTKFile>" << std::endl;
    outfile.close();
}

/**
 * @brief Creates a file.csv of the last simulation data like the original
 * CSV-file.
 * @param data An array which already read the CSV-file and saves POINT's.
 * @param length The size of the array.
 */
void printCSV(POINT *data, int length) {
    std::ofstream outfile("result.csv");
    outfile << "id,mass,pos_x,pos_y,pos_z,vel_x,vel_y,vel_z" << std::endl;
    for (int i = 0; i < length; i++) {
        outfile << data[i].id << "," << data[i].mass << "," << data[i].r[0]
                << "," << data[i].r[1] << "," << data[i].r[2] << ","
                << data[i].v[0] << "," << data[i].v[1] << "," << data[i].v[2]
                << std::endl;
    }
    outfile.close();
}
} 
