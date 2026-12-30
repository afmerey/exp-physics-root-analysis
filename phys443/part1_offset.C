{
    gStyle->SetOptFit(1111);
    TCanvas *c1 = new TCanvas("c1", "Part 1 - Zero Field Offset", 1000, 700);
    c1->SetGrid();

    const double R_G = 0.76; 
    const double G = 1.0 + (100.0 / R_G);

    const int N = 10;
    double I_mA[N]     = {3.91, 5.11, 6.30, 7.50, 8.71, 9.90, 11.10, 12.32, 13.52, 14.72};
    double V_out_mV[N] = {3.7,  2.3,  1.3,  0.1, -1.1, -1.3,  -2.2,  -1.3,  -1.5,  -1.9};

    const double sigma_I    = 0.01; 
    const double sigma_Vout = 0.1;  

    double V_H_uV[N];
    double I_err[N];
    double V_H_err_uV[N];

    for (int i = 0; i < N; i++) {
        V_H_uV[i]     = (V_out_mV[i] * 1000.0) / G;
        I_err[i]      = sigma_I;
        V_H_err_uV[i] = (sigma_Vout * 1000.0) / G;
    }

    TGraphErrors *gr = new TGraphErrors(N, I_mA, V_H_uV, I_err, V_H_err_uV);
    gr->SetTitle("Offset Voltage vs. Current (B = 0 mT); Current I (mA); Voltage V_{H} (#muV)");
    gr->SetMarkerStyle(2);
    gr->SetMarkerSize(1.1);
    gr->SetMarkerColor(kBlue + 2);
    gr->Draw("AP");

    TF1 *linFit = new TF1("linFit", "[0] + [1]*x", 3.5, 15.2);
    linFit->SetParameters(33.0, -3.7);
    linFit->SetParNames("p0 (#muV)", "#beta (#muV/mA)");
    linFit->SetLineColor(kRed);
    linFit->SetLineWidth(3);
    gr->Fit(linFit, "R");

    c1->Update();
    c1->SaveAs("part1_zero_field_offset.pdf");

    double p0       = linFit->GetParameter(0);
    double p0_err   = linFit->GetParError(0);
    double beta     = linFit->GetParameter(1);
    double beta_err = linFit->GetParError(1);

    double I_part2    = 14.73; 
    double V_corr_uV  = p0 + beta * I_part2;
    double V_corr_err = std::sqrt(std::pow(p0_err, 2) + std::pow(I_part2 * beta_err, 2));

    std::cout << "\n================ PART 1 FIT RESULTS (B = 0) ================" << std::endl;
    std::cout << "Gain G                 : " << G << std::endl;
    std::cout << "p0 (Intercept)         : " << p0 << " +/- " << p0_err << " uV" << std::endl;
    std::cout << "beta (Slope)           : " << beta << " +/- " << beta_err << " uV/mA" << std::endl;
    std::cout << "beta (SI)              : (" << beta * 1e-3 << " +/- " << beta_err * 1e-3 << ") Ohm" << std::endl;
    std::cout << "Chi2 / ndf             : " << linFit->GetChisquare() << " / " << linFit->GetNDF() << std::endl;
    std::cout << "V_offset(14.73 mA)     : " << V_corr_uV << " +/- " << V_corr_err << " uV" << std::endl;
    std::cout << "============================================================\n" << std::endl;
}                                        