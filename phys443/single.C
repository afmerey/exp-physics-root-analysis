{
    const int N = 4;
    const double lambda_mm = 650.0e-6;               // Diyot lazer dalga boyu (650 nm -> mm)
    const double a_nom = 0.16;                       // Tek yarik nominal genisligi (mm)
    const double L = 1528.0;                         // Yarik - ekran mesafesi (152.8 cm = 1528.0 mm)
    const double sigma_L = 1.0 * std::sqrt(2.0);     // Cetvel iki uc okumasi hatasi: 0.1*sqrt(2) cm (mm)
    const double sigma_totY = 1.0 * std::sqrt(2.0);  // Simetrik toplam mesafe hatasi (mm)
    const double sigma_y = sigma_totY / 2.0;         // Tek tarafli y_m = totY / 2 hatasi (mm)

    double m[N] = {1.0, 2.0, 3.0, 4.0};
    double totY[N] = {13.0, 25.0, 37.0, 50.0};       // 1.3, 2.5, 3.7, 5.0 cm -> mm
    double a_val[N], a_err[N];

    double sum_a = 0.0;
    double sum_err_sq = 0.0;

    for (int i = 0; i < N; i++) {
        double y = totY[i] / 2.0;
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
    double rel_err = std::abs(mean_a - a_nom) / a_nom * 100.0;

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "\n================= PART 2A: SINGLE SLIT (a = 0.16 mm) =================" << std::endl;
    for (int i = 0; i < N; i++) {
        std::cout << "m = " << i + 1
                  << " | 2*y = " << std::setprecision(1) << totY[i] << " mm"
                  << " | y = " << std::setprecision(2) << totY[i] / 2.0 << " mm"
                  << " | a = (" << std::setprecision(4) << a_val[i]
                  << " +/- " << a_err[i] << ") mm" << std::endl;
    }
    std::cout << "Mean Width (a)          : " << mean_a << " mm (" << std::setprecision(1) << mean_a * 1000.0 << " um)" << std::setprecision(4) << std::endl;
    std::cout << "Sample Std. Dev. (s)    : +/- " << std_a << " mm" << std::endl;
    std::cout << "Propagated Mean Error   : +/- " << prop_err << " mm" << std::endl;
    std::cout << "Relative Error (0.16mm) : %" << std::setprecision(2) << rel_err << std::endl;
    std::cout << "======================================================================\n" << std::endl;
}