#include "NanowireReadout.hh"

#include "G4AnalysisManager.hh"
#include "G4Exception.hh"
#include "Randomize.hh"

#include <algorithm>
#include <cmath>

//----------------------------------------------------------------------//
// Constructor: precomputes the bin-averaged single-photon kernel       //
// (same as bin_averaged_pulse in nanowire_detector_stage7.py)          //
//----------------------------------------------------------------------//

NanowireReadout::NanowireReadout(double dt_ns, double tmax_ns, double sigma_ns, double tau_ns, double mu_ns, double jitterFWHM_ns, double responsivity_nA, double tOffset_ns, int minPhotons_) : dt(dt_ns), tmax(tmax_ns), sigma(sigma_ns), tau(tau_ns), mu(mu_ns), sigmaJ(jitterFWHM_ns / 2.354820045), R(responsivity_nA), tOffset(tOffset_ns), minPhotons(minPhotons_) {

    if(dt <= 0 || tmax <= 0)
        G4Exception("NanowireReadout", "NW001", FatalException, "Nanowire dt and tmax must be positive");
    if(sigma <= 0 || tau <= 0 || sigmaJ < 0)
        G4Exception("NanowireReadout", "NW002", FatalException, "Nanowire sigma and tau must be positive, jitter >= 0");

    nTime = (int)std::lround(tmax / dt);
    if(nTime < 1 || std::abs(nTime * dt - tmax) > 1e-9 )
        G4Exception("NanowireReadout", "NW003", FatalException, "NanowireReadout tmax must be an integer multiple of dt");

    // The EMG peak has no closed form: search it numerically (0.1 ps steps)
    peak = 0;
    for(double t = 0; t < mu + 10 * tau; t += 1e-4) peak = std::max(peak, Pdf(t));

    // Fine kernel: kernel[j] = mean current over a bin of width dt ending j*h after the photon, h = dt/nSub
    double h = dt / nSub;
    kernel.resize(nTime * nSub);
    for(int j = 0; j < nTime * nSub; j++)
        kernel[j] = R * (PulseIntegral(j * h) - PulseIntegral(j * h - dt)) / dt;

    current.assign(nTime, 0.f); // Size fixed here: the ntuple column is bound to this vector
}


//----------------------------------------------------------------------//
// Exponentially Modified Gaussian (Gibson et al. 2019), unnormalized   //
//----------------------------------------------------------------------//
double NanowireReadout::Pdf(double t) const {
    double lambda = 1. / tau;
    return 0.5 * lambda * std::exp(0.5 * lambda * (2 * mu + lambda * sigma * sigma - 2 * t)) * std::erfc((mu + lambda * sigma * sigma - t) / (std::sqrt(2.) * sigma));
}

//----------------------------------------------------------------------//
// Integral of the unit-peak EMG pulse from 0 to t [ns] (EMG CDF)       //
//----------------------------------------------------------------------//

double NanowireReadout::PulseIntegral(double t) const {
    if (t <= 0) return 0.;
    double lambda = 1. / tau;
    double z = (t - mu) / sigma;
    double gauss = 0.5 * std::erfc(-z / std::sqrt(2.));
    double expo = 0.5 * std::exp(lambda * (2 * mu + lambda * sigma * sigma - 2 * t) / 2) * std::erfc((-z + lambda * sigma)/std::sqrt(2.));
    return (gauss - expo) / peak;
}

//----------------------------------------------------------------------//
// Clears the photons of the previous event                             //
//----------------------------------------------------------------------//
void NanowireReadout::Reset() {
    photonTimes.clear();
    tRef = 0;
    hasRef = false;
}

//----------------------------------------------------------------------//
// Stores the arrival time of one photon at a fiber end                 //
//----------------------------------------------------------------------//
void NanowireReadout::AddPhoton(int det, int layer, int fiber, int side, double t_ns) {
    photonTimes[std::make_tuple(det, layer, fiber, side)].push_back(t_ns);
}

//----------------------------------------------------------------------//
// Converts the photons of each fiber end into nanowire current [nA]    //
// and writes one ntuple row per fiber end                              //
//----------------------------------------------------------------------//
void NanowireReadout::FillNtuple(int ntupleId, int eventNumber) {
    if(!hasRef) return;

    auto man = G4AnalysisManager::Instance();
    std::vector<double> counts(nTime);
    std::vector<double> I(nTime);

    for(const auto& [key, times] : photonTimes) {
        std::fill(counts.begin(), counts.end(), 0.);
        std::fill(I.begin(), I.end(), 0.);

        //Histogram: bin k = [k*dt, (k+1)*dt), times relative to the event reference
        int nPhotons = 0;
        for(double t : times) {
            long k = (long)std::floor((t - tRef + tOffset) / dt);
            if(k < 0 || k >= nTime) continue;
            counts[k] += 1;
            nPhotons++;
        }
        if(nPhotons == 0 || nPhotons < minPhotons) continue;

        //Convolution with the kernel. Jitter per bin: all photons of bin k share one Gaussian delay
        for(int k=0; k < nTime; k++){
            if(counts[k] == 0) continue;
            long s = (sigmaJ > 0) ? std::lround(G4RandGauss::shoot(0., sigmaJ) / (dt / nSub)) : 0;
            for (int n=k; n < nTime; n++){
                long j = (long)(n - k) * nSub - s;
                if(j < 0) continue;
                if(j >= (long)kernel.size()) break;
                I[n] += counts[k] * kernel[j];
            }
        }
        for(int n=0; n < nTime; n++) current[n] = (float)I[n];

        man->FillNtupleIColumn(ntupleId, 0, eventNumber);
        man->FillNtupleIColumn(ntupleId, 1, std::get<0>(key));   // det
        man->FillNtupleIColumn(ntupleId, 2, std::get<1>(key));   // layer
        man->FillNtupleIColumn(ntupleId, 3, std::get<2>(key));   // fiber
        man->FillNtupleIColumn(ntupleId, 4, std::get<3>(key));   // side
        man->FillNtupleIColumn(ntupleId, 5, nPhotons);           // photons inside the window
        man->FillNtupleDColumn(ntupleId, 6, tRef);
        // Column 7 ("current") is read automatically from the bound vector `current`
        man->AddNtupleRow(ntupleId);
    }
}
