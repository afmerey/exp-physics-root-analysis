{
    gStyle->SetOptFit(1111);

    const int N = 4;
    const double lambda_nom = 650.0;                 // Nominal lazer dalga boyu (nm)
    const double L = 1528.0;                         // Yarık - ekran mesafesi (152.8 cm = 1528.0 mm)
    const double sigma_L = 1.0 * std::sqrt(2.0);     // Cetvel iki uç okuması hatası: 0.1*sqrt(2) cm (mm)
    const double sigma_totY = 1.0 * std::sqrt(2.0);  // Simetrik toplam mesafe hatası (mm)
    const double sigma_y = sigma_totY / 2.0;         // Tek taraflı y_m = totY / 2 hatası (mm)

    double m[N]     = {1.0, 2.0, 3.0, 4.0};
    double m_err[N] = {0.0, 0.0, 0.0, 0.0};

    // =========================================================================
    // 1. CIFT YARIK (d1 = 0.25 mm)
    // =========================================================================
    const double d1 = 0.25;
    double totY1[N] = {8.0, 16.0, 24.0, 32.0}; // 0.8, 1.6, 2.4, 3.2 cm -> mm
    double sin1[N], sin1_err[N], lam1[N], lam1_err[N];

    double sum1 = 0.0;
    for (int i = 0; i < N; i++) {
        double y = totY1[i] / 2.0;
        double r = std::sqrt(y * y + L * L);
        sin1[i] = y / r;

        double dsin_dy = (L * L) / std::pow(r, 3);
        double dsin_dL = -(y * L) / std::pow(r, 3);
        sin1_err[i] = std::sqrt(std::pow(dsin_dy * sigma_y, 2) + std::pow(dsin_dL * sigma_L, 2));

        lam1[i] = (d1 * sin1[i] / m[i]) * 1.0e6;
        lam1_err[i] = (d1 * sin1_err[i] / m[i]) * 1.0e6;
        sum1 += lam1[i];
    }

    double mean1 = sum1 / N;
    double sq1 = 0.0;
    for (int i = 0; i < N; i++) sq1 += std::pow(lam1[i] - mean1, 2);
    double std1 = std::sqrt(sq1 / (N - 1));
    double rel_err1 = std::abs(mean1 - lambda_nom) / lambda_nom * 100.0;

    TCanvas *c1 = new TCanvas("c1", "Double Slit d = 0.25 mm", 900, 700);
    c1->SetGrid();

    TGraphErrors *gr1 = new TGraphErrors(N, m, sin1, m_err, sin1_err);
    gr1->SetTitle("Double Slit Interference (d = 0.25 mm);Diffraction Order m;sin(#theta_{m})");
    gr1->SetMarkerStyle(3);
    gr1->SetMarkerColor(kBlue + 2);
    gr1->SetMarkerSize(1);
    gr1->Draw("AP");

    TF1 *fit1 = new TF1("fit1", "[0] + [1]*x", 0.5, 4.5);
    fit1->SetParameters(0.0, 0.0026);
    fit1->SetParNames("p_{0} (Offset)", "p_{1} (#lambda/d)");
    fit1->SetLineColor(kRed);
    fit1->SetLineWidth(3);
    gr1->Fit(fit1, "R");
    c1->Update();
    c1->SaveAs("double_slit_025mm.pdf");

    double lam1_fit = fit1->GetParameter(1) * d1 * 1.0e6;
    double lam1_fit_err = fit1->GetParError(1) * d1 * 1.0e6;

    // =========================================================================
    // 2. CIFT YARIK (d2 = 0.50 mm)
    // =========================================================================
    const double d2 = 0.50;
    double totY2[N] = {5.0, 9.0, 12.0, 16.0}; // 0.5, 0.9, 1.2, 1.6 cm -> mm
    double sin2[N], sin2_err[N], lam2[N], lam2_err[N];

    double sum2 = 0.0;
    for (int i = 0; i < N; i++) {
        double y = totY2[i] / 2.0;
        double r = std::sqrt(y * y + L * L);
        sin2[i] = y / r;

        double dsin_dy = (L * L) / std::pow(r, 3);
        double dsin_dL = -(y * L) / std::pow(r, 3);
        sin2_err[i] = std::sqrt(std::pow(dsin_dy * sigma_y, 2) + std::pow(dsin_dL * sigma_L, 2));

        lam2[i] = (d2 * sin2[i] / m[i]) * 1.0e6;
        lam2_err[i] = (d2 * sin2_err[i] / m[i]) * 1.0e6;
        sum2 += lam2[i];
    }

    double mean2 = sum2 / N;
    double sq2 = 0.0;
    for (int i = 0; i < N; i++) sq2 += std::pow(lam2[i] - mean2, 2);
    double std2 = std::sqrt(sq2 / (N - 1));
    double rel_err2 = std::abs(mean2 - lambda_nom) / lambda_nom * 100.0;

    TCanvas *c2 = new TCanvas("c2", "Double Slit d = 0.50 mm", 900, 700);
    c2->SetGrid();

    TGraphErrors *gr2 = new TGraphErrors(N, m, sin2, m_err, sin2_err);
    gr2->SetTitle("Double Slit Interference (d = 0.50 mm);Diffraction Order m;sin(#theta_{m})");
    gr2->SetMarkerStyle(3);
    gr2->SetMarkerColor(kBlue + 2);
    gr2->SetMarkerSize(1);
    gr2->Draw("AP");

    TF1 *fit2 = new TF1("fit2", "[0] + [1]*x", 0.5, 4.5);
    fit2->SetParameters(0.0, 0.0013);
    fit2->SetParNames("p_{0} (Offset)", "p_{1} (#lambda/d)");
    fit2->SetLineColor(kRed);
    fit2->SetLineWidth(3);
    gr2->Fit(fit2, "R");
    c2->Update();
    

    double lam2_fit = fit2->GetParameter(1) * d2 * 1.0e6;
    double lam2_fit_err = fit2->GetParError(1) * d2 * 1.0e6;

    // =========================================================================
    // 3. TERMINAL CIKTISI
    // =========================================================================
    std::cout << "\n================= PART 1: DOUBLE SLIT (d = 0.25 mm) =================" << std::endl;
    for (int i = 0; i < N; i++) {
        std::cout << "m = " << i + 1 << " | y = " << totY1[i] / 2.0
                  << " mm | lambda = " << lam1[i] << " +/- " << lam1_err[i] << " nm" << std::endl;
    }
    std::cout << "Mean lambda     : (" << mean1 << " +/- " << std1 << ") nm" << std::endl;
    std::cout << "Fit lambda      : (" << lam1_fit << " +/- " << lam1_fit_err << ") nm" << std::endl;
    std::cout << "Relative Error  : %" << rel_err1 << std::endl;

    std::cout << "\n================= PART 1: DOUBLE SLIT (d = 0.50 mm) =================" << std::endl;
    for (int i = 0; i < N; i++) {
        std::cout << "m = " << i + 1 << " | y = " << totY2[i] / 2.0
                  << " mm | lambda = " << lam2[i] << " +/- " << lam2_err[i] << " nm" << std::endl;
    }
    std::cout << "Mean lambda     : (" << mean2 << " +/- " << std2 << ") nm" << std::endl;
    std::cout << "Fit lambda      : (" << lam2_fit << " +/- " << lam2_fit_err << ") nm" << std::endl;
    std::cout << "Relative Error  : %" << rel_err2 << std::endl;
    std::cout << "=====================================================================\n" << std::endl;
}