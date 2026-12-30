{
    gStyle->SetOptFit(1111);
    TCanvas *c1 = new TCanvas("c1", "Part 3 - Longitudinal Resistance", 1000, 700);
    c1->SetGrid();

   
    const double L_mm     = 15.0 * 2.54; 
    const double L_err_mm = 0.5;         
    const double W_mm     = 25.4;        
    const double W_err_mm = 0.5;         

   
    const double alpha     = 0.123673;    
    const double alpha_err = 0.000260352;

    
    const int N = 10;
    double I_mA[N]      = {3.91,   5.11,   6.30,   7.50,   8.71,   9.90,   11.10,  12.32,   13.52,   14.72};
    double V_foil_mV[N] = {-325.7, -425.0, -524.0, -623.0, -725.0, -824.0, -923.0, -1024.0, -1123.0, -1223.0};

    const double sigma_I     = 0.01;
    const double sigma_Vfoil = 0.1;  

    double I_err[N];
    double V_foil_err[N];

    for (int i = 0; i < N; i++) {
        I_err[i]      = sigma_I;
        V_foil_err[i] = sigma_Vfoil;
    }

    TGraphErrors *gr = new TGraphErrors(N, I_mA, V_foil_mV, I_err, V_foil_err);
    gr->SetTitle("Longitudinal Voltage vs. Current (B = 0 mT); Current I (mA); Longitudinal Voltage V_{cd} (mV)");
    gr->SetMarkerStyle(2);
    gr->SetMarkerSize(1.1);
    gr->SetMarkerColor(kBlue + 2);
    gr->Draw("AP");

    TF1 *linFit = new TF1("linFit", "[0] + [1]*x", 3.5, 15.2);
    linFit->SetParameters(-1.0, -83.0);
    linFit->SetParNames("p0 (mV)", "Slope (#Omega)");
    linFit->SetLineColor(kRed);
    linFit->SetLineWidth(3);
    gr->Fit(linFit, "R");

    c1->Update();
    c1->SaveAs("part3_longitudinal_resistance.pdf");

    
    double R_ohm     = std::abs(linFit->GetParameter(1)); 
    double R_err_ohm = linFit->GetParError(1);

    
    double mu_SI     = (alpha * L_mm) / (R_ohm * W_mm);
    double mu_err_SI = mu_SI * std::sqrt(
        std::pow(alpha_err / alpha, 2) +
        std::pow(L_err_mm / L_mm, 2) +
        std::pow(R_err_ohm / R_ohm, 2) +
        std::pow(W_err_mm / W_mm, 2)
    );

   
    double mu_cm2     = mu_SI * 1e4;
    double mu_err_cm2 = mu_err_SI * 1e4;

    std::cout << "\n================ PART 3 FIT & MOBILITY RESULTS ================" << std::endl;
    std::cout << "p0 (Intercept)         : " << linFit->GetParameter(0) << " +/- " << linFit->GetParError(0) << " mV" << std::endl;
    std::cout << "Film Resistance R      : " << R_ohm << " +/- " << R_err_ohm << " Ohm" << std::endl;
    std::cout << "Chi2 / ndf             : " << linFit->GetChisquare() << " / " << linFit->GetNDF() << std::endl;
    std::cout << "Mobility mu (SI)       : (" << mu_SI << " +/- " << mu_err_SI << ") m^2/(V*s)" << std::endl;
    std::cout << "Mobility mu (cm^2/Vs)  : (" << mu_cm2 << " +/- " << mu_err_cm2 << ") cm^2/(V*s)" << std::endl;
    std::cout << "===============================================================\n" << std::endl;
}