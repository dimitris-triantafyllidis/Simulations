// clang-format off

#include <cstddef>
#include <cmath>
#include <tuple>
#include <iostream>
#include <iomanip>
#include <vector>
#include <array>
#include <random>
#include <cstdint>
#include <fstream>

template<typename T>
class Vector3
{
public:

    Vector3() = default;

    Vector3(const T &e0, const T &e1, const T &e2);

    template<typename T1>
    Vector3(const Vector3<T1> &other);

    template<typename T1>
    auto operator=(const Vector3<T1> &other) -> Vector3<T>&;

    auto operator[](const std::size_t &i) const -> const T&;
    auto operator[](const std::size_t &i) -> T&;

    template<typename T1> friend auto operator+(const Vector3<T1> &v1, const Vector3<T1> &v2) -> Vector3<T1>;
    template<typename T1> friend auto operator-(const Vector3<T1> &v1, const Vector3<T1> &v2) -> Vector3<T1>;
    template<typename T1> friend auto operator-(const Vector3<T1> &v)                         -> Vector3<T1>;
    template<typename T1> friend auto operator*(const Vector3<T1> &v, const T1 &a)            -> Vector3<T1>;
    template<typename T1> friend auto operator*(const T1 &a, const Vector3<T1> &v)            -> Vector3<T1>;
    template<typename T1> friend auto operator/(const Vector3<T1> &v, const T1 &a)            -> Vector3<T1>;
    template<typename T1> friend auto dot(const Vector3<T1> &v1, const Vector3<T1> &v2)       -> T1;
    template<typename T1> friend auto cross(const Vector3<T1> &v1, const Vector3<T1> &v2)     -> Vector3<T1>;

    auto operator+=(const Vector3<T> &v) -> Vector3<T>&;
    auto operator-=(const Vector3<T> &v) -> Vector3<T>&;
    auto operator*=(const T &a)          -> Vector3<T>&;
    auto operator/=(const T &a)          -> Vector3<T>&;

    auto length() const    -> T;
    auto length_sq() const -> T;

private:
    T e[3];
};

template<typename T>
Vector3<T>::Vector3(const T &e0, const T &e1, const T &e2)
{
    e[0] = e0;
    e[1] = e1;
    e[2] = e2;
}

template<typename T>
template<typename T1>
Vector3<T>::Vector3(const Vector3<T1> &other)
{
    e[0] = other[0];
    e[1] = other[1];
    e[2] = other[2];
}

template<typename T>
template<typename T1>
auto Vector3<T>::operator=(const Vector3<T1> &other) -> Vector3<T>&
{
    e[0] = other[0];
    e[1] = other[1];
    e[2] = other[2];
    return *this;
}

template<typename T>
auto Vector3<T>::operator[](const std::size_t &i) const -> const T&
{
    return e[i];
}

template<typename T>
auto Vector3<T>::operator[](const std::size_t &i) -> T&
{
    return e[i];
}

template<typename T>
auto operator+(const Vector3<T> &v1, const Vector3<T> &v2) -> Vector3<T>
{
    return Vector3<T> (
        v1.e[0] + v2.e[0],
        v1.e[1] + v2.e[1],
        v1.e[2] + v2.e[2]
    );
}

template<typename T>
auto operator-(const Vector3<T> &v1, const Vector3<T> &v2) -> Vector3<T>
{
    return Vector3<T> (
        v1.e[0] - v2.e[0],
        v1.e[1] - v2.e[1],
        v1.e[2] - v2.e[2]
    );
}

template<typename T>
auto operator*(const Vector3<T> &v, const T &a) -> Vector3<T>
{
    return Vector3<T> (
        v.e[0] * a,
        v.e[1] * a,
        v.e[2] * a
    );
}

template<typename T>
auto operator*(const T &a, const Vector3<T> &v) -> Vector3<T>
{
    return Vector3<T> (
        v.e[0] * a,
        v.e[1] * a,
        v.e[2] * a
    );
}

template<typename T>
auto operator/(const Vector3<T> &v, const T &a) -> Vector3<T>
{
    return Vector3<T> (
        v.e[0] / a,
        v.e[1] / a,
        v.e[2] / a
    );
}

template<typename T>
auto Vector3<T>::operator+=(const Vector3<T> &v) -> Vector3<T>&
{
    e[0] += v.e[0];
    e[1] += v.e[1];
    e[2] += v.e[2];
    return *this;
}

template<typename T>
auto Vector3<T>::operator-=(const Vector3<T> &v) -> Vector3<T>&
{
    e[0] -= v.e[0];
    e[1] -= v.e[1];
    e[2] -= v.e[2];
    return *this;
}

template<typename T>
auto operator-(const Vector3<T> &v) -> Vector3<T>
{
    return Vector3<T> (
        -v.e[0],
        -v.e[1],
        -v.e[2]
    );
}

template<typename T>
auto Vector3<T>::operator*=(const T &a) -> Vector3<T>&
{
    e[0] *= a;
    e[1] *= a;
    e[2] *= a;
    return *this;
}

template<typename T>
auto Vector3<T>::operator/=(const T &a) -> Vector3<T>&
{
    e[0] /= a;
    e[1] /= a;
    e[2] /= a;
    return *this;
}

template<typename T>
auto dot(const Vector3<T> &v1, const Vector3<T> &v2) -> T
{
    return
        v1.e[0] * v2.e[0] +
        v1.e[1] * v2.e[1] +
        v1.e[2] * v2.e[2];
}

template<typename T>
auto cross(const Vector3<T> &v1, const Vector3<T> &v2) -> Vector3<T>
{
    return Vector3<T> (
         v1.e[1] * v2.e[2] - v1.e[2] * v2.e[1],
        -v1.e[0] * v2.e[2] + v1.e[2] * v2.e[0],
         v1.e[0] * v2.e[1] - v1.e[1] * v2.e[0]
    );
}

template<typename T>
auto Vector3<T>::length() const -> T
{
    return std::sqrt (
        e[0] * e[0] +
        e[1] * e[1] +
        e[2] * e[2]
    );
}

template<typename T>
auto Vector3<T>::length_sq() const -> T
{
    return
        e[0] * e[0] +
        e[1] * e[1] +
        e[2] * e[2];
}

using Vector3d = Vector3<double>;
using Vector3f = Vector3<float>;

constexpr double lennard_jones_cutoff_distance = 2.5;

auto compute_energy (
    const Vector3d &r1,
    const Vector3d &r2
) -> double
{
    double dist_pow_2 = (r1 - r2).length_sq();
    if ( dist_pow_2 <= lennard_jones_cutoff_distance * lennard_jones_cutoff_distance )
    {
        double dist_pow_6 = dist_pow_2 * dist_pow_2 * dist_pow_2;
        double dist_pow_12 = dist_pow_6 * dist_pow_6;
        double shift = 4.0 / std::pow(lennard_jones_cutoff_distance, 12.0) -
                       4.0 / std::pow(lennard_jones_cutoff_distance, 6.0);
        double energy = 4.0 / dist_pow_12 - 4.0 / dist_pow_6 - shift;
        return energy;
    }
    else
    {
        return 0.0;
    }
}

std::tuple<Vector3d, double> compute_force(const Vector3d &r1,
  const Vector3d &r2)
{
    Vector3d v21 = r1 - r2;
    double dist = v21.length();
    if(dist <= lennard_jones_cutoff_distance)
    {
        double dist_pow_2 = dist * dist;
        double dist_pow_6 = dist_pow_2 * dist_pow_2 * dist_pow_2;
        double dist_pow_12 = dist_pow_6 * dist_pow_6;
        double dist_pow_7 = dist_pow_6 * dist;
        double dist_pow_13 = dist_pow_12 * dist;
        double force_mag = 48.0 / dist_pow_13 - 24.0 / dist_pow_7;
        Vector3d force_dir = v21 / dist;
        return std::make_tuple(force_dir, force_mag);
    }
    else
    {
        return std::make_tuple(Vector3d(0.0, 0.0, 0.0), 0.0);
    }
}

std::tuple<Vector3d, double, double, double>
compute_force_energy(const Vector3d &r1, const Vector3d &r2)
{
    Vector3d v21 = r1 - r2;
    double dist = v21.length();
    if(dist <= lennard_jones_cutoff_distance)
    {
        double dist_pow_2 = dist * dist;
        double dist_pow_6 = dist_pow_2 * dist_pow_2 * dist_pow_2;
        double dist_pow_12 = dist_pow_6 * dist_pow_6;
        double dist_pow_7 = dist_pow_6 * dist;
        double dist_pow_13 = dist_pow_12 * dist;

        double force_mag = 48.0 / dist_pow_13 - 24.0 / dist_pow_7;
        Vector3d force_dir = v21 / dist;

        double shift = 4.0 / std::pow(lennard_jones_cutoff_distance, 12.0) -
                       4.0 / std::pow(lennard_jones_cutoff_distance, 6.0);
        double energy = 4.0 / dist_pow_12 - 4.0 / dist_pow_6 - shift;

        return std::make_tuple(force_dir, force_mag, force_mag * dist, energy);
    }
    else
    {
        return std::make_tuple(Vector3d(0.0, 0.0, 0.0), 0.0, 0.0, 0.0);
    }
}

using box_idx_t = int16_t;

class Particle
{
public:
    Vector3d r;
    Vector3d v;
    Vector3d a;
    std::vector<std::size_t> nbrs;
    std::array<box_idx_t, 3> box_idcs;
};

class DataProcessor
{
public:
    std::size_t n;
    float edge_length;
    float time_step;
    std::size_t snapshot_dist;

    std::vector<float> e_p;
    std::vector<float> e_k;
    std::vector<float> temp;
    std::vector<float> pres;
    std::vector<std::vector<Vector3f>> r;
    std::vector<std::vector<Vector3f>> v;

    double compute_temperature();
    double compute_cv_per_particle();
    double compute_potential_energy_per_particle();
    double compute_kinetic_energy_per_particle();
    double compute_pressure();
    double compute_msd(const std::size_t &delta_snaps);
    double compute_vacf(const std::size_t &delta_snaps);

    void clear();
};

double DataProcessor::compute_temperature()
{
    double avg = 0.0;
    for ( const auto &t : temp ) avg += t;
    return avg / temp.size();
}

double DataProcessor::compute_potential_energy_per_particle()
{
    double avg = 0.0;
    for ( const auto &p : e_p ) avg += p;
    return avg / (e_p.size() * n);
}

double DataProcessor::compute_kinetic_energy_per_particle()
{
    double avg = 0.0;
    for ( const auto &k : e_k ) avg += k;
    return avg / (e_k.size() * n);
}

double DataProcessor::compute_pressure()
{
    double avg = 0.0;
    for ( const auto &p : pres ) avg += p;
    return avg / pres.size();
}

double DataProcessor::compute_cv_per_particle()
{
    double avg1 = 0.0;
    double avg2 = 0.0;
    for(std::size_t i = 0; i < e_p.size(); i++)
    {
        double e_tot = e_p[i] + e_k[i];
        avg1 += e_tot;
        avg2 += e_tot * e_tot;
    }
    avg1 /= e_p.size();
    avg2 /= e_p.size();
    double t = compute_temperature();
    return (avg2 - avg1 * avg1) / (t * t * n);
}

double DataProcessor::compute_msd(const std::size_t &delta_snaps)
{
    double avg = 0.0;
    for(std::size_t i = 0; i < r.size() - delta_snaps; i++)
    {
        for(std::size_t j = 0; j < n; j++)
        {
            avg += (r[i][j] - r[i+delta_snaps][j]).length_sq();
        }
    }
    return avg / (n * (r.size() - delta_snaps));
}

double DataProcessor::compute_vacf(const std::size_t &delta_snaps)
{
    double avg = 0.0;
    for(std::size_t i = 0; i < v.size() - delta_snaps; i++)
    {
        for(std::size_t j = 0; j < n; j++)
        {
            avg += dot(v[i][j], v[i+delta_snaps][j]);
        }
    }
    return avg / (n * (v.size() - delta_snaps));
}

void DataProcessor::clear()
{
    e_p.clear();
    e_k.clear();
    temp.clear();
    pres.clear();
    r.clear();
    v.clear();
}


class SimulationBox
{
public:
    SimulationBox(const std::size_t &n,
                  const double &a_edge_length,
                  const double &a_temperature_sp);

    Vector3d compute_cm_velocity();
    void freeze_cm_translation();
    void initialize_particle_velocities();
    double compute_temperature();
    void control_temperature();

    void wrap_particle_position(const std::size_t &idx);

    Vector3d get_nearest_image(const std::size_t &i,
                               const std::size_t &j);

    void update_neighbour_info();

    std::tuple<Vector3d, double, double>
    compute_particle_force_energy(const std::size_t &i);

    void initialize_particle_positions();
    void velocity_verlet_step();

    double compute_ulrc();
    double compute_plrc();

private:
    std::vector<Particle> particles;
    double edge_length;
    double volume;
    double temperature_sp;
    double thermostat_strength;
    double time_step;
    double dist_cut_verlet;
    int nbr_info_upd_ival;
    int step_cnt;
    std::mt19937 prng;

public:
    DataProcessor data_proc;
};

SimulationBox::SimulationBox(const std::size_t &n,
                             const double &a_edge_length,
                             const double &a_temperature_sp)
: particles(n),
  edge_length(a_edge_length),
  volume(a_edge_length * a_edge_length * a_edge_length),
  temperature_sp(a_temperature_sp),
  thermostat_strength(0.01),
  time_step(5e-5),
  dist_cut_verlet(4.0),
  nbr_info_upd_ival(10),
  step_cnt(0),
  prng()
{
    data_proc.n = n;
    data_proc.edge_length = a_edge_length;
    data_proc.time_step = time_step;
    data_proc.snapshot_dist = 1000;

    initialize_particle_positions();
    initialize_particle_velocities();

    for(std::size_t i = 0; i < particles.size(); i++)
        particles[i].a = Vector3d(0.0, 0.0, 0.0);

}

Vector3d SimulationBox::compute_cm_velocity()
{
    Vector3d v_cm(0.0, 0.0, 0.0);
    for(std::size_t i = 0; i < particles.size(); i++)
    {
        v_cm += particles[i].v;
    }
    v_cm /= particles.size();
    return v_cm;
}

void SimulationBox::freeze_cm_translation()
{
    Vector3d v_cm = compute_cm_velocity();
    for(std::size_t i = 0; i < particles.size(); i++)
    {
        particles[i].v -= v_cm;
    }
}

void SimulationBox::initialize_particle_velocities()
{
    std::normal_distribution<double> nrd(0.0, std::sqrt(temperature_sp));
    for(std::size_t i = 0; i < particles.size(); i++)
    {
        particles[i].v[0] = nrd(prng);
        particles[i].v[1] = nrd(prng);
        particles[i].v[2] = nrd(prng);
    }
    freeze_cm_translation();
}

double SimulationBox::compute_temperature()
{
    double sum_sq_speed = 0.0;
    for(std::size_t i = 0; i < particles.size(); i++)
    {
        sum_sq_speed += particles[i].v.length_sq();
    }
    return sum_sq_speed / (3.0 * particles.size());
}

void SimulationBox::control_temperature()
{
    double temperature = compute_temperature();
    for(std::size_t i = 0; i < particles.size(); i++)
        particles[i].v *= std::sqrt(1.0 + thermostat_strength
                                    * (temperature_sp / temperature - 1.0));
}

void SimulationBox::wrap_particle_position(const std::size_t &idx)
{
    for(int k = 0; k < 3; k++)
    {
        if(particles[idx].r[k] >= edge_length)
        {
            particles[idx].r[k] -= edge_length;
            particles[idx].box_idcs[k]++;
        }
        else if(particles[idx].r[k] < 0)
        {
            particles[idx].r[k] += edge_length;
            particles[idx].box_idcs[k]--;
        }
    }
}

Vector3d SimulationBox::get_nearest_image(const std::size_t &i,
                                          const std::size_t &j)
{
    Vector3d nimg = particles[j].r;

    for(int k = 0; k < 3; k++)
    {
        double d = particles[i].r[k] - particles[j].r[k];
        if(d > 0.5 * edge_length)
            nimg[k] += edge_length;
        else if(d < -0.5 * edge_length)
            nimg[k] -= edge_length;
    }

    return nimg;
}

void SimulationBox::update_neighbour_info()
{
    for(std::size_t i = 0; i < particles.size(); i++)
    {
        particles[i].nbrs.resize(0);
        for(std::size_t j = i + 1; j < particles.size(); j++)
        {
            Vector3d nearest_image = get_nearest_image(i, j);
            double dist_pow_2 = (particles[i].r - nearest_image).length_sq();
            if(dist_pow_2 <= (dist_cut_verlet * dist_cut_verlet))
            {
                particles[i].nbrs.push_back(j);
            }
        }
    }
}

double SimulationBox::compute_ulrc()
{
    return particles.size() * (8.0/3.0) * M_PI *
           (particles.size() / volume) *
           ((1.0/3.0) * std::pow(lennard_jones_cutoff_distance, -9.0) - std::pow(lennard_jones_cutoff_distance, -3.0));
}

double SimulationBox::compute_plrc()
{
    return (16.0/3.0) * M_PI *
           (particles.size() / volume) * (particles.size() / volume) *
           ((2.0/3.0) * std::pow(lennard_jones_cutoff_distance, -9.0) - std::pow(lennard_jones_cutoff_distance, -3.0));
}

void SimulationBox::initialize_particle_positions()
{
    double cbrtn = std::ceil(std::cbrt((double)particles.size()));
    double delta = edge_length / cbrtn;

    for(std::size_t i = 0; i < cbrtn; i++)
    {
        for(std::size_t j = 0; j < cbrtn; j++)
        {
            for(std::size_t k = 0; k < cbrtn; k++)
            {
                std::size_t idx = i * cbrtn * cbrtn
                                + j * cbrtn + k;
                if(idx < particles.size())
                {
                    particles[idx].r[0] = delta * i;
                    particles[idx].r[1] = delta * j;
                    particles[idx].r[2] = delta * k;
                    particles[idx].box_idcs[0] = particles[idx].box_idcs[1]
                                               = particles[idx].box_idcs[2]= 0;
                }
            }
        }
    }

    double max_perturb_per_coord = (dist_cut_verlet - lennard_jones_cutoff_distance) / 64.0;
    std::size_t mc_nb_info_upd_ival = (dist_cut_verlet - lennard_jones_cutoff_distance)
                                       / (max_perturb_per_coord * 2.0);

    std::uniform_real_distribution<double> urd_pert(-max_perturb_per_coord,
                                                     max_perturb_per_coord);
    std::uniform_real_distribution<double> urd_0_1(0.0, 1.0);

    std::size_t mc_successes = 0;
    std::size_t mc_successes_2 = 0;
    std::size_t mc_nb_info_upd_counter = 0;

    std::size_t mc_iterations = 2000000;

    double ui = 0.0;
    double uf = 0.0;

    update_neighbour_info();

    for(std::size_t it1 = 0; it1 < particles.size(); it1++)
    {
        for(std::size_t it2 = 0; it2 < particles[it1].nbrs.size(); it2++)
        {
            std::size_t idx = particles[it1].nbrs[it2];
            Vector3d r2 = get_nearest_image(it1, idx);
            ui += compute_energy(particles[it1].r, r2);
        }
    }

    std::vector<Particle> initial_cfg = particles;

    std::cout << '\n' << "Starting Monte Carlo Equilibration..."
              << '\n' << '\n';

    for(std::size_t i = 1; i <= mc_iterations; i++)
    {
        if((i % 5000) == 0)
        {
            double current_percent_accepted = 100.0 * ((double)mc_successes_2 / 5000.0);
            mc_successes_2 = 0;
            std::cout << "Try No: " << i
                      << " | Pot. E.: " << (uf + compute_ulrc()) / particles.size()
                      << " | Current % accepted: " << current_percent_accepted
                      << '\n';
        }

        for(std::size_t j = 0; j < particles.size(); j++)
        {
            particles[j].r[i%3] += urd_pert(prng);
            wrap_particle_position(j);
        }

        if(mc_nb_info_upd_counter == mc_nb_info_upd_ival)
        {
            update_neighbour_info();
            mc_nb_info_upd_counter = 0;
        }

        uf = 0.0;
        for(std::size_t it1 = 0; it1 < particles.size(); it1++)
        {
            for(std::size_t it2 = 0; it2 < particles[it1].nbrs.size(); it2++)
            {
                std::size_t idx = particles[it1].nbrs[it2];
                Vector3d r2 = get_nearest_image(it1, idx);
                uf += compute_energy(particles[it1].r, r2);
            }
        }

        if(uf <= ui)
        {
            mc_successes++;
            mc_successes_2++;
            mc_nb_info_upd_counter++;
            ui = uf;
            initial_cfg = particles;
        }
        else
        {
            double p_accept = std::exp(-(uf-ui)/temperature_sp);
            if(urd_0_1(prng) <= p_accept)
            {
                mc_successes++;
                mc_successes_2++;
                mc_nb_info_upd_counter++;
                ui = uf;
                initial_cfg = particles;
            }
            else
            {
                for(std::size_t psi = 0; psi < particles.size(); psi++)
                {
                    particles[psi].r = initial_cfg[psi].r;
                    particles[psi].v = initial_cfg[psi].v;
                    particles[psi].a = initial_cfg[psi].a;
                    particles[psi].box_idcs = initial_cfg[psi].box_idcs;
                }
                uf = ui;
            }
        }
    }
}

void SimulationBox::velocity_verlet_step()
{
    if(step_cnt % nbr_info_upd_ival == 0)
        update_neighbour_info();

    static double acc_temp, acc_press, acc_ep, acc_et;

    freeze_cm_translation();
    control_temperature();

    double total_energy = 0.0;
    double e_p = 0.0;
    double e_k = 0.0;
    double pressure = 0.0;
    double temperature = compute_temperature();

    std::vector<Vector3d> a_new(particles.size());

    for(std::size_t i = 0; i < particles.size(); i++)
    {
        particles[i].r = particles[i].r
                       + particles[i].v * time_step
                       + particles[i].a * time_step * time_step * 0.5;
        wrap_particle_position(i);
    }

    for(std::size_t i = 0; i < particles.size(); i++) {
        a_new[i] = Vector3d(0.0, 0.0, 0.0);
    }

    for(std::size_t i = 0; i < particles.size(); i++)
    {
        for(std::size_t j = 0; j < particles[i].nbrs.size(); j++)
        {
            std::size_t idx = particles[i].nbrs[j];
            Vector3d rj = get_nearest_image(i, idx);
            auto fe = compute_force_energy(particles[i].r, rj);
            a_new[i] += std::get<0>(fe) * std::get<1>(fe);
            a_new[idx] -= std::get<0>(fe) * std::get<1>(fe);
            pressure += std::get<2>(fe);
            e_p += std::get<3>(fe);
        }
    }

    for(std::size_t i = 0; i < particles.size(); i++)
    {
        particles[i].v = particles[i].v
                       + 0.5 * time_step * (particles[i].a + a_new[i]);
        particles[i].a = a_new[i];
    }

    pressure /= 3.0;
    pressure += particles.size() * temperature;
    pressure /= volume;
    pressure += compute_plrc();

    e_p += compute_ulrc();

    acc_temp += temperature;
    acc_press += pressure;
    acc_ep += e_p / particles.size();

    e_k = 1.5 * particles.size() * temperature;

    total_energy = e_p + e_k;

    acc_et += total_energy / particles.size();

    step_cnt++;

    if(step_cnt == 1)
    {
        std::cout << '\n' << "Starting Verlet Simulation..."
                  << '\n' << '\n';
        std::cout << std::setw(16) << std::right << "Step Range"
                  << std::setw(10) << std::right << "Avg. T."
                  << std::setw(16) << std::right << "Avg P."
                  << std::setw(16) << std::right << "Avg. E. Pot."
                  << std::setw(16) << std::right << "Avg. E. Tot."
                  << '\n';
    }
    else if((step_cnt % 5000) == 0)
    {
        std::cout << std::setw(8) << std::right << step_cnt - 4999
                  << '-'
                  << std::setw(7) << std::right << step_cnt
                  << std::setw(10) << std::right << acc_temp / 5000
                  << std::setw(16) << std::right << acc_press / 5000
                  << std::setw(16) << std::right << acc_ep / 5000
                  << std::setw(16) << std::right << acc_et / 5000
                  << '\n';
        acc_temp = acc_press = acc_ep = acc_et = 0.0;
    }

    data_proc.e_p.push_back(e_p);
    data_proc.e_k.push_back(e_k);
    data_proc.pres.push_back(pressure);
    data_proc.temp.push_back(temperature);
    if((step_cnt % data_proc.snapshot_dist) == 0)
    {
        data_proc.r.push_back(std::vector<Vector3f>());
        data_proc.v.push_back(std::vector<Vector3f>());
        for(std::size_t i = 0; i < particles.size(); i++)
        {
            Vector3d unwrapped_r(
              particles[i].r[0] + edge_length * particles[i].box_idcs[0],
              particles[i].r[1] + edge_length * particles[i].box_idcs[1],
              particles[i].r[2] + edge_length * particles[i].box_idcs[2]);

            data_proc.r[data_proc.r.size() - 1].push_back(unwrapped_r);
            data_proc.v[data_proc.v.size() - 1].push_back(particles[i].v);
        }
    }

}

int main()
{
    std::size_t n = 216;
    double rho = 0.1;
    double temp_sp = 4;
    std::size_t n_verlet_steps = 600000;

    SimulationBox box(n, std::cbrt(n/rho), temp_sp);

    std::vector<float> msd[4];
    std::vector<float> vacf[4];
    float temp[4];
    float pres[4];
    float cv[4];
    float e_p[4];
    float e_t[4];
    float diff_msd[4];
    float diff_vacf[4];
    float diff_msd_min_max[4][2];

    for(std::size_t k = 0; k < 4; k++)
    {
        msd[k].clear();
        vacf[k].clear();

        for(std::size_t i = 0; i < n_verlet_steps; i++)
        {
            box.velocity_verlet_step();
        }

        std::size_t n_snaps = box.data_proc.r.size();

        for(std::size_t i = 0; i < (n_snaps * 0.75); i++)
        {
            msd[k].push_back(box.data_proc.compute_msd(i));
            vacf[k].push_back(box.data_proc.compute_vacf(i));
        }

        temp[k] = box.data_proc.compute_temperature();
        pres[k] = box.data_proc.compute_pressure();
        cv[k] = box.data_proc.compute_cv_per_particle();
        e_p[k] = box.data_proc.compute_potential_energy_per_particle();
        e_t[k] = e_p[k] + box.data_proc.compute_kinetic_energy_per_particle();

        diff_vacf[k] = vacf[k][0] + vacf[k][n_snaps * 0.75 - 1];
        for(std::size_t i = 1; i < (n_snaps * 0.75 - 1); i++)
        {
            diff_vacf[k] += 2 * vacf[k][i];
        }
        diff_vacf[k] *= (1.0/2.0) * (1.0/3.0) * box.data_proc.time_step
                                              * box.data_proc.snapshot_dist;

        double sx = 0.0;
        double sy = 0.0;
        double sxy = 0.0;
        double sx2 = 0.0;
        double slope_min = 0.0;
        double slope_max = 0.0;
        double b = 0.0;
        std::size_t ndata = 0;

        std::size_t i0 = msd[k].size() * 0.75;

        slope_min = msd[k][i0] - msd[k][i0-1];
        slope_max = msd[k][i0] - msd[k][i0-1];

        for(std::size_t i = i0; i < msd[k].size(); i++)
        {
            ndata++;
            double x = (i - i0) * box.data_proc.time_step
                                * box.data_proc.snapshot_dist;
            double y = msd[k][i];
            sx += x;
            sy += y;
            sxy += x*y;
            sx2 += x*x;

            double slope = msd[k][i] - msd[k][i-1];

            if(slope < slope_min)
                slope_min = slope;
            else if(slope > slope_max)
                slope_max = slope;

        }

        slope_min /= 6 * box.data_proc.time_step * box.data_proc.snapshot_dist;
        slope_max /= 6 * box.data_proc.time_step * box.data_proc.snapshot_dist;

        diff_msd_min_max[k][0] = slope_min;
        diff_msd_min_max[k][1] = slope_max;

        b = (ndata*sxy - sx*sy) / (ndata*sx2 - sx*sx);

        diff_msd[k] = b / 6.0;
        box.data_proc.clear();
    }

    std::string output_file_1_name = "md_output_1_"
                                    + std::to_string(rho) + "_"
                                    + std::to_string(temp_sp) + "_"
                                    + std::to_string(n);
    std::ofstream out_file;
    out_file.open(output_file_1_name);


    for(std::size_t i = 0; i < vacf[0].size(); i++)
    {
        out_file << i * box.data_proc.time_step
                      * box.data_proc.snapshot_dist << " "
                 << msd[0][i] << " "
                 << msd[1][i] << " "
                 << msd[2][i] << " "
                 << msd[3][i] << " "
                 << vacf[0][i] << " "
                 << vacf[1][i] << " "
                 << vacf[2][i] << " "
                 << vacf[3][i] << " "
                 << '\n';
    }

    out_file.close();

    std::string output_file_2_name = "md_output_2_"
                                    + std::to_string(rho) + "_"
                                    + std::to_string(temp_sp) + "_"
                                    + std::to_string(n);

    out_file.open(output_file_2_name);

    std::cout << '\n';
    std::cout << "Dvacf: " << diff_vacf[0] << ' ' << diff_vacf[1] << ' '
                           << diff_vacf[2] << ' ' << diff_vacf[3] << '\n';

    std::cout << "Dmsd: " << diff_msd[0] << ' ' << diff_msd[1] << ' '
                          << diff_msd[2] << ' ' << diff_msd[3] << '\n';

    std::cout << "Dmsd min: " << diff_msd_min_max[0][0] << ' '
                              << diff_msd_min_max[1][0] << ' '
                              << diff_msd_min_max[2][0] << ' '
                              << diff_msd_min_max[3][0] << '\n';

    std::cout << "Dmsd max: " << diff_msd_min_max[0][1] << ' '
                              << diff_msd_min_max[1][1] << ' '
                              << diff_msd_min_max[2][1] << ' '
                              << diff_msd_min_max[3][1] << '\n';

    std::cout << "Temperature: " << temp[0] << ' ' << temp[1] << ' '
                                 << temp[2] << ' ' << temp[3] << '\n';

    std::cout << "Pressure: " << pres[0] << ' ' << pres[1] << ' '
                              << pres[2] << ' ' << pres[3] << '\n';

    std::cout << "CV per Particle: " << cv[0] << ' ' << cv[1] << ' '
                                     << cv[2] << ' ' << cv[3] << '\n';

    std::cout << "Potential Energy per Particle: "
              << e_p[0] << ' ' << e_p[1] << ' '
              << e_p[2] << ' ' << e_p[3] << '\n';

    std::cout << "Total Energy per Particle: "
              << e_t[0] << ' ' << e_t[1]<< ' '
              << e_t[2] << ' ' << e_t[3] << '\n';

    out_file << "Dvacf: " << diff_vacf[0] << ' ' << diff_vacf[1] << ' '
                          << diff_vacf[2] << ' ' << diff_vacf[3] << '\n';

    out_file << "Dmsd: " << diff_msd[0] << ' ' << diff_msd[1] << ' '
                        << diff_msd[2] << ' ' << diff_msd[3] << '\n';

    out_file << "Dmsd min: " << diff_msd_min_max[0][0] << ' '
                             << diff_msd_min_max[1][0] << ' '
                             << diff_msd_min_max[2][0] << ' '
                             << diff_msd_min_max[3][0] << '\n';

    out_file << "Dmsd max: " << diff_msd_min_max[0][1] << ' '
                             << diff_msd_min_max[1][1] << ' '
                             << diff_msd_min_max[2][1] << ' '
                             << diff_msd_min_max[3][1] << '\n';

    out_file << "Temperature: " << temp[0] << ' ' << temp[1] << ' '
                                << temp[2] << ' ' << temp[3] << '\n';

    out_file << "Pressure: " << pres[0] << ' ' << pres[1] << ' '
                             << pres[2] << ' ' << pres[3] << '\n';

    out_file << "CV Per Particle: " << cv[0] << ' ' << cv[1] << ' '
                                    << cv[2] << ' ' << cv[3] << '\n';

    out_file << "Potential Energy Per Particle: "
             << e_p[0] << ' ' << e_p[1] << ' '
             << e_p[2] << ' ' << e_p[3] << '\n';

    out_file << "Total Energy Per Particle: "
             << e_t[0] << ' ' << e_t[1] << ' '
             << e_t[2] << ' ' << e_t[3] << '\n';

    out_file.close();

    return 0;
}

// clang-format on
