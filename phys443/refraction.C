{
    const int M = 10;                                  // Michelson olcum sayisi (N = 20..110)
    const double n_nom = 1.515;                        // Cam plakanin nominal kirilma indisi
    const double lambda = 632.8e-6;                    // He-Ne lazer dalga boyu (632.8 nm -> mm)
    const double t = 6.50;                             // Cam plaka kalinligi (0.65 cm -> 6.50 mm)
    const double sigma_t = 0.10;                       // Kumpas belirsizligi (0.01 cm -> 0.10 mm)
    const double deg2rad = TMath::Pi() / 180.0;

    // =========================================================================
    // 1. MICHELSON INTERFEROMETRESI YONTEMI
    // =========================================================================
    const double theta0 = 1.1;                         // N=0 baslangic aci ofseti (derece)
    const double sigma_th = (0.1 * std::sqrt(2.0)) * deg2rad; // Iki aci okumasi farki hatasi (rad)

    double N_fringe[M]   = {20, 30, 40, 50, 60, 70, 80, 90, 100, 110};
    double theta_read[M] = {5.0, 6.8, 7.4, 8.0, 8.9, 9.7, 10.0, 10.6, 11.2, 11.6};
    double n_mich[M], n_mich_err[M];

    double sum_n = 0.0;
    double sum_err_sq = 0.0;

    for (int i = 0; i < M; i++) {
        double Nf = N_fringe[i];
        double th = (theta_read[i] - theta0) * deg2rad;

        // Denklem (12): Kirilma indisi
        double num = (2.0 * t - Nf * lambda) * (1.0 - std::cos(th)) + (Nf * Nf * lambda * lambda) / (4.0 * t);
        double den = 2.0 * t * (1.0 - std::cos(th)) - Nf * lambda;
        n_mich[i] = num / den;

        // Analitik kismi turevler (Denklem 10'un kapali turevi)
        double sq = std::sqrt(n_mich[i] * n_mich[i] - std::pow(std::sin(th), 2));
        double df_dn = (n_mich[i] / sq) - 1.0;
        double dn_dth = std::sin(th) * ((std::cos(th) / sq) - 1.0) / df_dn;
        double dn_dt  = -(Nf * lambda) / (2.0 * t * t * df_dn);

        n_mich_err[i] = std::sqrt(std::pow(dn_dth * sigma_th, 2) + std::pow(dn_dt * sigma_t, 2));

        sum_n += n_mich[i];
        sum_err_sq += std::pow(n_mich_err[i], 2);
    }

    double mean_mich = sum_n / M;
    double prop_err_mich = std::sqrt(sum_err_sq) / M;
    double sq_diff = 0.0;
    for (int i = 0; i < M; i++) sq_diff += std::pow(n_mich[i] - mean_mich, 2);
    double std_mich = std::sqrt(sq_diff / (M - 1));
    double rel_err_mich = std::abs(mean_mich - n_nom) / n_nom * 100.0;

    // =========================================================================
    // 2. PFUND YONTEMI
    // =========================================================================
    const double D_pfund = 20.0;                       // Karanlik daire capi (2.0 cm -> 20.0 mm)
    const double sigma_D = 2.0;                        // Cap belirsizligi (0.2 cm -> 2.0 mm)

    double u = (4.0 * t) / D_pfund;
    double n_pfund = std::sqrt(1.0 + u * u);

    double sigma_u = u * std::sqrt(std::pow(sigma_t / t, 2) + std::pow(sigma_D / D_pfund, 2));
    double n_pfund_err = (u / n_pfund) * sigma_u;
    double rel_err_pfund = std::abs(n_pfund - n_nom) / n_nom * 100.0;

    // =========================================================================
    // 3. TERMINAL CIKTISI
    // =========================================================================
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "\n================= PART 3A: MICHELSON INTERFEROMETER =================" << std::endl;
    for (int i = 0; i < M; i++) {
        std::cout << "N = " << std::setw(3) << (int)N_fringe[i]
                  << " | theta_net = " << std::setprecision(1) << std::setw(4) << (theta_read[i] - theta0) << " deg"
                  << " | n = (" << std::setprecision(4) << n_mich[i]
                  << " +/- " << n_mich_err[i] << ")" << std::endl;
    }
    std::cout << "Mean Refractive Index (n) : " << mean_mich << std::endl;
    std::cout << "Sample Std. Dev. (s)      : +/- " << std_mich << std::endl;
    std::cout << "Propagated Mean Error     : +/- " << prop_err_mich << std::endl;
    std::cout << "Relative Error (1.515)    : %" << std::setprecision(2) << rel_err_mich << std::endl;

    std::cout << std::setprecision(4);
    std::cout << "\n==================== PART 3B: PFUND'S METHOD =======================" << std::endl;
    std::cout << "Dark Circle Diameter (D)  : " << std::setprecision(1) << D_pfund << " +/- " << sigma_D << " mm" << std::endl;
    std::cout << "Glass Thickness (t)       : " << std::setprecision(2) << t << " +/- " << sigma_t << " mm" << std::endl;
    std::cout << std::setprecision(4);
    std::cout << "Refractive Index (n)      : (" << n_pfund << " +/- " << n_pfund_err << ")" << std::endl;
    std::cout << "Relative Error (1.515)    : %" << std::setprecision(2) << rel_err_pfund << std::endl;
    std::cout << "====================================================================\n" << std::endl;
}