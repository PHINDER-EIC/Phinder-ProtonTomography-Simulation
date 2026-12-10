// NanowireReadout.hh
#ifndef NanowireReadout_h
#define NanowireReadout_h 1
#include <map>
#include <tuple>
#include <vector>

class NanowireReadout {
public:
    NanowireReadout(double dt_ns, double tmax_ns, double sigma_ns, double tau_ns, double mu_ns, double jitterFWHM_ns, double responsivity_nA, double tOffset_ns, int minPhotons);
    void Reset();                                                        // al empezar cada evento
    void AddPhoton(int det, int layer, int fiber, int side, double t_ns);
    void SetReferenceTime(double t_ns) { tRef = t_ns; hasRef = true; }
    void FillNtuple(int ntupleId, int eventNumber);                      // una fila por extremo de fibra
    std::vector<float>& CurrentBuffer() { return current; }              // ligado a la columna vectorial
private:
    double Pdf(double t) const; // EMG sin normalizar
    double PulseIntegral(double t) const;
    static constexpr int nSub = 10; // Subdivisiones de dt para el kernel (0.5 ps)
    double dt, tmax, sigma, tau, mu, sigmaJ, R, tOffset, peak, tRef = 0;
    bool hasRef = false;
    int nTime, minPhotons;
    std::vector<double> kernel; // ahora tiene nTime * nSub puntos
    std::map<std::tuple<int,int,int,int>, std::vector<double>> photonTimes; // (det,layer,fiber,side) -> t
    std::vector<float> current;
};
#endif
