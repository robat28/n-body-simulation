#pragma once
#include "Phase_1.hpp"

namespace nbody {

struct TreePoint {
    double mass;
    double r[3];
};

struct Node {
    double mass = 0.;
    double centreOfMass[3] = {0., 0., 0.};

    enum Direction {
        LEFT_TOP_FRONT,
        RIGHT_TOP_FRONT,
        LEFT_BOTTOM_FRONT,
        RIGHT_BOTTOM_FRONT,
        LEFT_TOP_BACK,
        RIGHT_TOP_BACK,
        LEFT_BOTTOM_BACK,
        RIGHT_BOTTOM_BACK,
        ALL
    };

    std::unique_ptr<Node> children[ALL] = {nullptr};

    /**
    * @brief Compares the x, y and z coordinates of the node to the centre and
    returns the fitting
    * child to the Node.
    * @param xNode x-coordinate of the Node.
    * @param yNode y-coordinate of the Node.
    * @param zNode z-coordinate of the Node.
    * @param xCentre x-coordinate of the Centre of the current Node.
    * @param yCentre y-coordinate of the Centre of the current Node.
    * @param zCentre z-coordinate of the Centre of the current Node.
    * @param width The size of the edge.
    * @return tuple of int = Index of Child (e.g. RIGHT_TOP_FRONT),
                       double = x-coordinate of the Centre of the child,
                       double = y-coordinate of the Centre of the child,
                       double = z-coordinate of the Centre of the child.
    */
    std::tuple<int, double, double, double> searchFittingChild(
        double xNode, double yNode, double zNode, double xCentre,
        double yCentre, double zCentre, double width) {
        width /= 2;
        if (xNode >= xCentre) {
            if (yNode >= yCentre) {
                if (zNode >= zCentre) {
                    return std::make_tuple(RIGHT_TOP_FRONT, xCentre + width,
                                           yCentre + width, zCentre + width);
                } else {
                    return std::make_tuple(RIGHT_TOP_BACK, xCentre + width,
                                           yCentre + width, zCentre - width);
                }
            } else {
                if (zNode >= zCentre) {
                    return std::make_tuple(RIGHT_BOTTOM_FRONT, xCentre + width,
                                           yCentre - width, zCentre + width);
                } else {
                    return std::make_tuple(RIGHT_BOTTOM_BACK, xCentre + width,
                                           yCentre - width, zCentre - width);
                }
            }
        } else {
            if (yNode >= yCentre) {
                if (zNode >= zCentre) {
                    return std::make_tuple(LEFT_TOP_FRONT, xCentre - width,
                                           yCentre + width, zCentre + width);
                } else {
                    return std::make_tuple(LEFT_TOP_BACK, xCentre - width,
                                           yCentre + width, zCentre - width);
                }
            } else {
                if (zNode >= zCentre) {
                    return std::make_tuple(LEFT_BOTTOM_FRONT, xCentre - width,
                                           yCentre - width, zCentre + width);
                } else {
                    return std::make_tuple(LEFT_BOTTOM_BACK, xCentre - width,
                                           yCentre - width, zCentre - width);
                }
            }
        }
    }

    /**
    * @brief Uses the original searchFittingChild method by using the position
    of the
    * the Treenodes as xNode, yNode, zNode.
    * @param point A TreePoint that only saves the mass and the position.
    * @param xCentre x-coordinate of the Centre of the current Node.
    * @param yCentre y-coordinate of the Centre of the current Node.
    * @param zCentre z-coordinate of the Centre of the current Node.
    * @param width The size of the edge.
    * @return tuple of int = Index of Child (e.g. RIGHT_TOP_FRONT),
                       double = x-coordinate of the Centre of the child,
                       double = y-coordinate of the Centre of the child,
                       double = z-coordinate of the Centre of the child.
    */
    auto searchFittingChild(TreePoint point, double xCentre, double yCentre,
                            double zCentre, double width) {
        return searchFittingChild(point.r[0], point.r[1], point.r[2], xCentre,
                                  yCentre, zCentre, width);
    }

    /**
    * @brief Uses the original searchFittingChild method by using the centre of
    mass of the
    * the Node as xNode, yNode, zNode.
    * @param node A Node that saves all information.
    * @param xCentre x-coordinate of the Centre of the current Node.
    * @param yCentre y-coordinate of the Centre of the current Node.
    * @param zCentre z-coordinate of the Centre of the current Node.
    * @param width The size of the edge.
    * @return tuple of int = Index of Child (e.g. RIGHT_TOP_FRONT),
                       double = x-coordinate of the Centre of the child,
                       double = y-coordinate of the Centre of the child,
                       double = z-coordinate of the Centre of the child.
    */
    auto searchFittingChild(Node &node, double xCentre, double yCentre,
                            double zCentre, double width) {
        return searchFittingChild(node.centreOfMass[0], node.centreOfMass[1],
                                  node.centreOfMass[2], xCentre, yCentre,
                                  zCentre, width);
    }

    /**
     * @brief Checks if all the children are nullptr. If all children are
     * nullptr, it returns true. If only one child is != nullpointer, it returns
     * false.
     * @return true
     * @return false
     */
    bool isLeaf() {
        for (int i = 0; i < ALL; ++i) {
            if (children[i] != nullptr) {
                return false;
            }
        }
        return true;
    }

    /**
     * @brief Assigns the mass and the centre of mass of the Node you are using
     * this method on to the mass and the centre of the parameter Node.
     * @param node The Node you want the mass the centre of mass from.
     */
    void copyElement(Node *node) {
        mass = node->mass;
        centreOfMass[0] = node->centreOfMass[0];
        centreOfMass[1] = node->centreOfMass[1];
        centreOfMass[2] = node->centreOfMass[2];
    }

    /**
     * @brief Assigns the mass and the centre of mass of the Node you are using
     * this method on to the mass and the position of the point.
     * @param point The point you want the mass the position from.
     */
    void copyElement(TreePoint point) {
        mass = point.mass;
        centreOfMass[0] = point.r[0];
        centreOfMass[1] = point.r[1];
        centreOfMass[2] = point.r[2];
    }

    /**
     * @brief Updates the mass and the centre of Mass on the current Node with
     * the mass and COM of all their children.
     */
    void updateMassAndPosition() {
        mass = 0;
        centreOfMass[0] = 0;
        centreOfMass[1] = 0;
        centreOfMass[2] = 0;
        for (int i = 0; i < ALL; i++) {
            if (auto &child = children[i]; child != nullptr) {
                mass += child->mass;
                centreOfMass[0] += child->mass * child->centreOfMass[0];
                centreOfMass[1] += child->mass * child->centreOfMass[1];
                centreOfMass[2] += child->mass * child->centreOfMass[2];
            }
        }
        centreOfMass[0] /= mass;
        centreOfMass[1] /= mass;
        centreOfMass[2] /= mass;
    }
};

struct Octree {
    std::optional<Node> root;
    double edge;

    Octree(double edge) { this->edge = edge; }

    /**
     * @brief Creates for every point from data a TreePoints and inserts them
     * all into the tree.
     * @param length The size of the array.
     * @param data An array which already read the CSV-file and saves POINT's.
     */
    void initialize(int length, nbody::POINT *data) {
        for (int particle = 0; particle < length; particle++) {
            TreePoint p;
            p.mass = data[particle].mass;
            p.r[0] = data[particle].r[0];
            p.r[1] = data[particle].r[1];
            p.r[2] = data[particle].r[2];
            insert(p);
        }
    }

    /**
     * @brief The first step of the insertion. If root isn't initialize, then
     * the inputPoint is set to the root. Else the actual insertion beginns.
     * @param inputPoint The TreePoint that got created in the initialize
     * method.
     */
    void insert(nbody::TreePoint inputPoint) {
        if (!root.has_value()) {
            Node root;
            root.copyElement(inputPoint);
            this->root = std::move(root);
            return;
        }
        insert(inputPoint, &root.value(), 0., 0., 0., 1);
    }

    /**
     * @brief First we search the fitting child for the inputPoint. If the Node
     * we're currently in is a leaf, then we check in which of the children the
     * two values would go, if they are the same, headNode takes the place of
     * the child and we call the function again on the inputPoint. If headNode
     * is an internal node and the fitting child is a nullprt, a new Node is
     * created and it takes the value of inputPoint. Else the inputPoint gets
     * inserted recursevly in the fittng child. NOTE: (1 << depth) = Bit shift,
     * e.g. depth goes + 1, then the result goes from 2^0 to 2^1 etc.
     * @param inputPoint The TreePoint that got created in the initialize
     * method.
     * @param headNode The Node I'm currently in.
     * @param x x-coordinate of the Centre of the child.
     * @param y y-coordinate of the Centre of the child.
     * @param z z-coordinate of the Centre of the child.
     * @param depth The level of the tree at which the headNode is.
     */
    void insert(nbody::TreePoint inputPoint, Node *headNode, double x, double y,
                double z, int depth) {
        double width = edge / (1 << depth);
        auto [newIdx, newChildx, newChildy, newChildz] =
            headNode->searchFittingChild(inputPoint, x, y, z, width);
        if (headNode->isLeaf()) {
            auto [leafIdx, leafChildx, leafChildy, leafChildz] =
                headNode->searchFittingChild(*headNode, x, y, z, width);
            if (leafIdx == newIdx) {
                headNode->children[leafIdx].reset(new Node());
                auto child = headNode->children[leafIdx].get();
                child->copyElement(headNode);
                insert(inputPoint, child, leafChildx, leafChildy, leafChildz,
                       depth + 1);
                headNode->updateMassAndPosition();
                return;
            }
            headNode->children[leafIdx].reset(new Node());
            Node *child1 = headNode->children[leafIdx].get();
            headNode->children[newIdx].reset(new Node());
            Node *child2 = headNode->children[newIdx].get();
            child1->copyElement(headNode);
            child2->copyElement(inputPoint);
            headNode->updateMassAndPosition();
            return;
        }
        Node *child = headNode->children[newIdx].get();
        if (child == nullptr) {
            headNode->children[newIdx] = std::make_unique<Node>();
            headNode->children[newIdx]->copyElement(inputPoint);
            headNode->updateMassAndPosition();
            return;
        }
        insert(inputPoint, child, newChildx, newChildy, newChildz, depth + 1);
        headNode->updateMassAndPosition();
    }
};

/**
 * @brief Gets the edge size of the root Node. Root Node is the big cube around
 * everything.
 * @param data An array which already read the CSV-file and saves POINT's.
 * @param length The size of the array.
 * @return double
 */
double getEdgeSize(POINT *data, int length) {
    double edgeSize = 0;
    for (int particle = 0; particle < length; particle++) {
        if (fabs(data[particle].r[0]) > edgeSize) {
            edgeSize = fabs(data[particle].r[0]);
        }
        if (fabs(data[particle].r[1]) > edgeSize) {
            edgeSize = fabs(data[particle].r[1]);
        }
        if (fabs(data[particle].r[2]) > edgeSize) {
            edgeSize = fabs(data[particle].r[2]);
        }
    }
    edgeSize *= 2;
    return edgeSize;
}

/**
 * @brief Calculates the distance between the centre of Mass of mass and the
 * point itself.
 * @param centreOfMass An Array which contains the position of the total Mass in
 * a Node.
 * @param r An Array which contains the x, y, z of a particle.
 * @return double
 */
double calculateDistanceSquared(double *centreOfMass, double *r) {
    double distance;
    distance = (r[0] - centreOfMass[0]) * (r[0] - centreOfMass[0]) +
               (r[1] - centreOfMass[1]) * (r[1] - centreOfMass[1]) +
               (r[2] - centreOfMass[2]) * (r[2] - centreOfMass[2]);
    return distance;
}

/**
 * @brief Checks, if you can use the pseudo Node to skip many calculations.
 * @param theta Given parameter.
 * @param edge The edge of the Node.
 * @param distance The calculated distance between the Pseudo Node and the
 * particle.
 * @return true
 * @return false
 */
bool pseudoParticle(double theta, double edge, double distance) {
    return (edge / distance) < theta;
}

/**
 * @brief The actual calculation and update of the particle. If pseudoParticle
 * is true or the node is a leaf, the particle gets updated. Else search all
 * children that are not a nullptr and use the funtion recursevly.
 * @param point The particle that gets updated.
 * @param node A Node that saves all information.
 * @param theta Given parameter.
 * @param depth The level of the tree at which the headNode is.
 * @param edge The edge of the Node.
 */
void updateAccelerationBH(POINT &point, Node *node, double theta, int depth,
                          double edge) {
    double distance;
    double width = edge / (1 << depth);
    distance = calculateDistanceSquared(node->centreOfMass, point.r);
    if (pseudoParticle(theta * theta, width * width, distance) ||
        node->isLeaf()) {
        distance += 0.01;
        distance = distance * distance * distance;
        distance = sqrt(distance);
        point.a[0] +=
            G * node->mass * (node->centreOfMass[0] - point.r[0]) / distance;
        point.a[1] +=
            G * node->mass * (node->centreOfMass[1] - point.r[1]) / distance;
        point.a[2] +=
            G * node->mass * (node->centreOfMass[2] - point.r[2]) / distance;
    } else {
        for (int i = 0; i < Node::ALL; i++) {
            if (Node *child = node->children[i].get(); child != nullptr) {
                updateAccelerationBH(point, child, theta, depth + 1, edge);
            }
        }
    }
}

/**
 * @brief Updates the acceleration of the particle. Sets the acceleration at the
 * beginning to 0.
 * @param point The particle that gets updated.
 * @param tree The Octree you are using.
 * @param theta Given parameter.
 */
void updateAccelerationBH(POINT &point, Octree &tree, double theta) {
    point.a[0] = 0.;
    point.a[1] = 0.;
    point.a[2] = 0.;
    updateAccelerationBH(point, &tree.root.value(), theta, 0, tree.edge);
}

/**
 * @brief Updates the acceleration of all particles. Uses updateAccelerationBH
 * times the number of particles.
 * @param data An array which already read the CSV-file and saves POINT's.
 * @param length The size of the array.
 * @param theta Given parameter.
 */
void calculateAccelerationBH(POINT *data, int length, double theta) {
    double edge = getEdgeSize(data, length);
    Octree tree = Octree(edge);
    tree.initialize(length, data);
    for (int particle = 0; particle < length; particle++) {
        updateAccelerationBH(data[particle], tree, theta);
    }
    tree.root.reset();
}

/**
 * @brief This function updates the values of the position velocitiy and
 * acceleration, of the particles in the system after one time unit dt has
 * passed.
 * @param data An array which already read the CSV-file and saves POINT's.
 * @param dt The timesteps.
 * @param length The size of the array.
 * @param theta Given parameter.
 */
void leapFrogBH(POINT *data, double dt, int length, double theta) {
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
    calculateAccelerationBH(data, length, theta);
    // calculate v at t + dt
    for (int particle = 0; particle < length; particle++) {
        data[particle].v[0] += data[particle].a[0] * dt;
        data[particle].v[1] += data[particle].a[1] * dt;
        data[particle].v[2] += data[particle].a[2] * dt;
    }
}

/**
 * @brief It uses the same if statement as the acceleration for checking if you
 * can use the pseudoNode. Calculates the potential energy of the particles by
 * adding the potential energies of all particles and multiply it with the
 * gravitational constant negated. Potential energy is calculated by multipling
 * the mass of two patricles and dividing it with the distance.
 * @param potentialEnergy The potential energy of all particles.
 * @param point The point you are calculate the distance from.
 * @param node A Node that saves all information.
 * @param theta Given parameter.
 * @param depth The level of the tree at which the headNode is.
 * @param edge The edge of the Node.
 */
void updatePotentialEnergy(double &potentialEnergy, POINT &point, Node *node,
                           double theta, int depth, double edge) {
    double distance;
    double width = edge / (1 << depth);
    distance = calculateDistanceSquared(node->centreOfMass, point.r);
    if (pseudoParticle(theta * theta, width * width, distance) ||
        node->isLeaf()) {
        distance += 0.01;
        distance = sqrt(distance);
        potentialEnergy += point.mass * node->mass / distance;
    } else {
        for (int i = 0; i < Node::ALL; i++) {
            if (Node *child = node->children[i].get(); child != nullptr) {
                updatePotentialEnergy(potentialEnergy, point, child, theta,
                                      depth + 1, edge);
            }
        }
    }
}

/**
 * @brief Calculates the potential energy of the particles by adding the
 * potential energies of all particles and multiply it with the gravitational
 * constant negated. Potential energy is calculated by multipling the mass of
 * two patricles and dividing it with the distance.
 * @param data An array which already read the CSV-file and saves POINT's.
 * @param length The size of the array.
 * @param theta Given parameter.
 * @return double The value of the potential energy.
 */
double potentialEnergyBH(POINT *data, int length, double theta) {
    double edge = getEdgeSize(data, length);
    Octree tree = Octree(edge);
    tree.initialize(length, data);
    double potentialEnergy = 0.;
    for (int particle = 0; particle < length; particle++) {
        updatePotentialEnergy(potentialEnergy, data[particle],
                              &tree.root.value(), theta, 0, tree.edge);
    }
    potentialEnergy *= -G / 2;
    tree.root.reset();
    return potentialEnergy;
}

/**
 * @brief Creates a file.vtp which contains the position, mass, velocity,
 * acceleration of each particle and the kinetic-, potential- and total energy
 * of the Galaxy. Also it contains the offsets and connectivity needed for
 * Paraview for compiling.
 * @param data An array which already read the CSV-file and saves POINT's.
 * @param timeStep the time step for the name of the .vtp file
 * @param length The size of the array.
 * @param theta Given parameter.
 */
void printVTPBH(POINT *data, int timeStep, int length, double theta) {
    double kE = kineticEnergy(data, length);
    double pE = potentialEnergyBH(data, length, theta);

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
 * @brief Reads the data file and another data file for comparison and
 * calculates the diference to the brute-force-algorithm.
 * @param file A file.csv in the right format.
 * @param compareFile A file.csv in the right format for comparsion.
 * @param dataFile An Array to safe the elements of file.
 * @param dataCompareFile An Array to safe the elements of compareFile.
 * @return double
 */
double calculateError(std::string file, std::string compareFile,
                      POINT *dataFile, POINT *dataCompareFile) {
    readCSVtoArray(dataFile, file);
    readCSVtoArray(dataCompareFile, compareFile);
    double error = 0.;
    for (int i = 0; i < 800; i++) {
        double errorSQ = 0.;
        errorSQ += (dataFile[i].r[0] - dataCompareFile[i].r[0]) *
                   (dataFile[i].r[0] - dataCompareFile[i].r[0]);
        errorSQ += (dataFile[i].r[1] - dataCompareFile[i].r[1]) *
                   (dataFile[i].r[1] - dataCompareFile[i].r[1]);
        errorSQ += (dataFile[i].r[2] - dataCompareFile[i].r[2]) *
                   (dataFile[i].r[2] - dataCompareFile[i].r[2]);
        errorSQ = sqrt(errorSQ);
        error += errorSQ;
    }
    return error;
}

} 
