// Duane-Hunt Analysis for 15 kV (PHYS 442)
{
    gStyle->SetOptFit(1111);
    TCanvas *c1 = new TCanvas("c1", "Duane-Hunt 30 kV", 1000, 700);
    c1->SetGrid();

    // 1. Veriyi oku (theta, Rate, d_theta, d_Rate)
    TGraphErrors *rawGraph = new TGraphErrors("Xray_30kV.txt", "%lg %lg %lg %lg");
    int nPoints = rawGraph->GetN();

    // Kalibrasyon parametreleri ve kafes sabiti
    const double p0_cal = -0.276892;
    const double p1_cal = 0.989424;
    const double d_spacing = 282.0; // pm (NaCl kafes aralığı)
    const double deg2rad = TMath::Pi() / 180.0;

    TGraphErrors *waveGraph = new TGraphErrors();
    waveGraph->SetTitle("Continuous X-Ray Spectrum at 30 kV;Wavelength #lambda (pm);Intensity (Imp/s)");

    for (int i = 0; i < nPoints; i++) {
        double th_exp, rate, d_th, d_rate;
        rawGraph->GetPoint(i, th_exp, rate);
        d_th = rawGraph->GetErrorX(i);
        d_rate = rawGraph->GetErrorY(i);

        // Açı kalibrasyonu
        double th_cal = p1_cal * th_exp + p0_cal;
        double th_rad = th_cal * deg2rad;

        // Bragg Yasası: lambda = 2*d*sin(theta) (pm cinsinden)
        double lambda = 2.0 * d_spacing * std::sin(th_rad);

        // Hata yayılımı: d_lambda = 2*d*cos(theta) * (pi/180) * d_theta
        double d_lambda = 2.0 * d_spacing * std::cos(th_rad) * deg2rad * d_th;

        waveGraph->SetPoint(i, lambda, rate);
        waveGraph->SetPointError(i, d_lambda, d_rate);
    }

    waveGraph->SetMarkerStyle(20);
    waveGraph->SetMarkerSize(0.7);
    waveGraph->SetMarkerColor(kBlue+2);
    waveGraph->Draw("AP");

    waveGraph->GetXaxis()->SetLimits(30.0, 140.0);
    waveGraph->SetMinimum(-2.0);
    waveGraph->SetMaximum(650.0);

    // 2. Lineer Yükseliş Bölgesi Fit (81.5 pm - 89.5 pm arası, 9 veri noktası)
    // R(lambda) = p0 + p1 * lambda
    TF1 *linFit = new TF1("linFit", "[0] + [1]*x", 44, 52);
    linFit->SetParameters(-250.0, 5.5);
    linFit->SetParNames("p0 (Intercept)", "p1 (Slope)");
    linFit->SetLineColor(kRed);
    linFit->SetLineWidth(3);

    waveGraph->Fit(linFit, "R");

    // Kılavuz kuralı: Fit doğrusunu yatay ekseni kestiği noktaya kadar uzat
    TF1 *extLine = new TF1("extLine", "[0] + [1]*x", 35.0, 55.0);
    extLine->SetParameters(linFit->GetParameter(0), linFit->GetParameter(1));
    extLine->SetLineColor(kRed);
    extLine->SetLineStyle(2); // Kesikli çizgi
    extLine->Draw("SAME");

    c1->Update();

    // 3. lambda_min, f_max ve Hata Hesaplamaları
    double p0 = linFit->GetParameter(0);
    double p0_err = linFit->GetParError(0);
    double p1 = linFit->GetParameter(1);
    double p1_err = linFit->GetParError(1);

    // R = 0 -> lambda_min = -p0 / p1
    double lambda_min_pm = -p0 / p1;
    double lambda_min_err = lambda_min_pm * std::sqrt(std::pow(p0_err / p0, 2) + std::pow(p1_err / p1, 2));

    double c_light = 2.99792458e8; // m/s
    double lambda_min_m = lambda_min_pm * 1e-12;
    double lambda_min_m_err = lambda_min_err * 1e-12;

    double f_max = c_light / lambda_min_m;
    double f_max_err = f_max * (lambda_min_err / lambda_min_pm);

    std::cout << "\n================= 30 kV DUANE-HUNT SONUCLARI =================" << std::endl;
    std::cout << "p0 (Intercept)   : " << p0 << " +/- " << p0_err << std::endl;
    std::cout << "p1 (Slope)       : " << p1 << " +/- " << p1_err << std::endl;
    std::cout << "Chi2 / ndf       : " << linFit->GetChisquare() / linFit->GetNDF() << std::endl;
    std::cout << "lambda_min (pm)  : " << lambda_min_pm << " +/- " << lambda_min_err << " pm" << std::endl;
    std::cout << "lambda_min (m)   : (" << lambda_min_m << " +/- " << lambda_min_m_err << ") m" << std::endl;
    std::cout << "f_max (Hz)       : (" << f_max / 1e18 << " +/- " << f_max_err / 1e18 << ") x 10^18 Hz" << std::endl;
    std::cout << "==============================================================\n" << std::endl;
}
