{
    const int N = 4;
    const int nHair = 3;
    const double lambda_mm = 650.0e-6;               // Diyot lazer dalga boyu (650 nm -> mm)
    const double L = 1000.0;                         // Sac teli - ekran mesafesi (~100 cm = 1000.0 mm)
    const double sigma_L = 10.0;                     // Yaklasik mesafe okumasi belirsizligi (+/- 1.0 cm = 10.0 mm)
    const double sigma_totY = 1.0 * std::sqrt(2.0);  // Simetrik toplam mesafe cetvel hatasi (mm)
    const double sigma_y = sigma_totY / 2.0;         // Tek tarafli y_m = totY / 2 hatasi (mm)

    double m[N] = {1.0, 2.0, 3.0, 4.0};

    const char* names[nHair] = {
        "SAC TELI 1 (Anonim)",
        "SAC TELI 2 (Eren)",
        "SAC TELI 3 (Nil)"
    };

    double totY[nHair][N] = {
        {13.0, 25.0, 38.0, 50.0},   // Anonim: 1.3, 2.5, 3.8, 5.0 cm -> mm
        {26.0, 52.0, 76.0, 102.0},  // Eren:   2.6, 5.2, 7.6, 10.2 cm -> mm
        {10.0, 21.0, 34.0, 45.0}    // Nil:    1.0, 2.1, 3.4, 4.5 cm -> mm
    };

    std::cout << std::fixed << std::setprecision(4);

    for (int s = 0; s < nHair; s++) {
        double a_val[N], a_err[N];
        double sum_a = 0.0;
        double sum_err_sq = 0.0;

        for (int i = 0; i < N; i++) {
            double y = totY[s][i] / 2.0;
            double r = std::sqrt(y * y + L * L);
            double sin_th = y / r;

            // Kesin Taylor hata yayilimi
            double dsin_dy = (L * L) / std::pow(r, 3);
            double dsin_dL = -(y * L) / std::pow(r, 3);
            double sin_err = std::sqrt(std::pow(dsin_dy * sigma_y, 2) + std::pow(dsin_dL * sigma_L, 2));

            a_val[i] = (m[i] * lambda_mm) / sin_th;
            a_err[i] = a_val[i] * (sin_err / sin_th);

            sum_a += a_val[i];
            sum_err_sq += std::pow(a_err[i], 2);
        }

        double mean_a = sum_a / N;
        double prop_err = std::sqrt(sum_err_sq) / N;
        double sq_diff = 0.0;
        for (int i = 0; i < N; i++) sq_diff += std::pow(a_val[i] - mean_a, 2);
        double std_a = std::sqrt(sq_diff / (N - 1));

        std::cout << "\n================= PART 2B: " << names[s] << " =================" << std::endl;
        for (int i = 0; i < N; i++) {
            std::cout << "m = " << i + 1
                      << " | 2*y = " << std::setprecision(1) << totY[s][i] << " mm"
                      << " | y = " << std::setprecision(2) << totY[s][i] / 2.0 << " mm"
                      << " | a = (" << std::setprecision(4) << a_val[i]
                      << " +/- " << a_err[i] << ") mm" << std::endl;
        }
        std::cout << "Mean Thickness (a)      : " << mean_a << " mm (" << std::setprecision(1) << mean_a * 1000.0 << " um)" << std::setprecision(4) << std::endl;
        std::cout << "Sample Std. Dev. (s)    : +/- " << std_a << " mm" << std::endl;
        std::cout << "Propagated Mean Error   : +/- " << prop_err << " mm" << std::endl;
    }
    std::cout << "=====================================================================\n" << std::endl;
}