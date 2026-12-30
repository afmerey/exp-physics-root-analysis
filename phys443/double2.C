{
    const int N = 4;
    const double lambda_nom = 650.0;                 // Nominal lazer dalga boyu (nm)
    const double L = 1528.0;                         // Yarik - ekran mesafesi (152.8 cm = 1528.0 mm)
    const double sigma_L = 1.0 * std::sqrt(2.0);     // Cetvel iki uc okumasi hatasi: 0.1*sqrt(2) cm (mm)
    const double sigma_totY = 1.0 * std::sqrt(2.0);  // Simetrik toplam mesafe hatasi (mm)
    const double sigma_y = sigma_totY / 2.0;         // Tek tarafli y_m = totY / 2 hatasi (mm)

    double m[N] = {1.0, 2.0, 3.0, 4.0};

    // =========================================================================
    // 1. CIFT YARIK (d1 = 0.25 mm)
    // =========================================================================
    const double d1 = 0.25;
    double totY1[N] = {8.0, 16.0, 24.0, 32.0}; // 0.8, 1.6, 2.4, 3.2 cm -> mm
    double lam1[N], lam1_err[N];

    double sum1 = 0.0;
    double sum1_err_sq = 0.0;
    for (int i = 0; i < N; i++) {
        double y = totY1[i] / 2.0;
        double r = std::sqrt(y * y + L * L);
        double sin_th = y / r;

        double dsin_dy = (L * L) / std::pow(r, 3);
        double dsin_dL = -(y * L) / std::pow(r, 3);
        double sin_err = std::sqrt(std::pow(dsin_dy * sigma_y, 2) + std::pow(dsin_dL * sigma_L, 2));

        lam1[i] = (d1 * sin_th / m[i]) * 1.0e6;
        lam1_err[i] = (d1 * sin_err / m[i]) * 1.0e6;

        sum1 += lam1[i];
        sum1_err_sq += std::pow(lam1_err[i], 2);
    }

    double mean1 = sum1 / N;
    double prop_err1 = std::sqrt(sum1_err_sq) / N;
    double sq1 = 0.0;
    for (int i = 0; i < N; i++) sq1 += std::pow(lam1[i] - mean1, 2);
    double std1 = std::sqrt(sq1 / (N - 1));
    double rel_err1 = std::abs(mean1 - lambda_nom) / lambda_nom * 100.0;

    // =========================================================================
    // 2. CIFT YARIK (d2 = 0.50 mm)
    // =========================================================================
    const double d2 = 0.50;
    double totY2[N] = {5.0, 9.0, 12.0, 16.0}; // 0.5, 0.9, 1.2, 1.6 cm -> mm
    double lam2[N], lam2_err[N];

    double sum2 = 0.0;
    double sum2_err_sq = 0.0;
    for (int i = 0; i < N; i++) {
        double y = totY2[i] / 2.0;
        double r = std::sqrt(y * y + L * L);
        double sin_th = y / r;

        double dsin_dy = (L * L) / std::pow(r, 3);
        double dsin_dL = -(y * L) / std::pow(r, 3);
        double sin_err = std::sqrt(std::pow(dsin_dy * sigma_y, 2) + std::pow(dsin_dL * sigma_L, 2));

        lam2[i] = (d2 * sin_th / m[i]) * 1.0e6;
        lam2_err[i] = (d2 * sin_err / m[i]) * 1.0e6;

        sum2 += lam2[i];
        sum2_err_sq += std::pow(lam2_err[i], 2);
    }

    double mean2 = sum2 / N;
    double prop_err2 = std::sqrt(sum2_err_sq) / N;
    double sq2 = 0.0;
    for (int i = 0; i < N; i++) sq2 += std::pow(lam2[i] - mean2, 2);
    double std2 = std::sqrt(sq2 / (N - 1));
    double rel_err2 = std::abs(mean2 - lambda_nom) / lambda_nom * 100.0;

    // =========================================================================
    // 3. TERMINAL CIKTISI
    // =========================================================================
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\n================= PART 1: DOUBLE SLIT (d = 0.25 mm) =================" << std::endl;
    for (int i = 0; i < N; i++) {
        std::cout << "m = " << i + 1
                  << " | 2*y = " << totY1[i] << " mm"
                  << " | y = " << totY1[i] / 2.0 << " mm"
                  << " | lambda = (" << lam1[i] << " +/- " << lam1_err[i] << ") nm" << std::endl;
    }
    std::cout << "Mean lambda             : " << mean1 << " nm" << std::endl;
    std::cout << "Sample Std. Dev. (s)    : +/- " << std1 << " nm" << std::endl;
    std::cout << "Propagated Mean Error   : +/- " << prop_err1 << " nm" << std::endl;
    std::cout << "Relative Error (650 nm) : %" << rel_err1 << std::endl;

    std::cout << "\n================= PART 1: DOUBLE SLIT (d = 0.50 mm) =================" << std::endl;
    for (int i = 0; i < N; i++) {
        std::cout << "m = " << i + 1
                  << " | 2*y = " << totY2[i] << " mm"
                  << " | y = " << totY2[i] / 2.0 << " mm"
                  << " | lambda = (" << lam2[i] << " +/- " << lam2_err[i] << ") nm" << std::endl;
    }
    std::cout << "Mean lambda             : " << mean2 << " nm" << std::endl;
    std::cout << "Sample Std. Dev. (s)    : +/- " << std2 << " nm" << std::endl;
    std::cout << "Propagated Mean Error   : +/- " << prop_err2 << " nm" << std::endl;
    std::cout << "Relative Error (650 nm) : %" << rel_err2 << std::endl;
    std::cout << "=====================================================================\n" << std::endl;
}