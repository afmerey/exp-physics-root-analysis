{
    gStyle->SetOptFit(1111);
    TCanvas *c1 = new TCanvas("c1", "Part 2 - Hall Voltage vs Magnetic Field", 1000, 700);
    c1->SetGrid();

    const double R_G      = 0.76;           
    const double G        = 1.0 + (100.0 / R_G);
    const double t_m      = 100.0e-9;        
    const double e_charge = 1.60217663e-19;  

    const double I_mA     = 14.73;           
    const double I_err_mA = 0.01;            
    const double I_A      = I_mA * 1e-3;     
    const double I_err_A  = I_err_mA * 1e-3; 

    
    const double beta_SI     = -0.00369358; 
    const double beta_err_SI = 6.9218e-05;   
    const double V_offset_uV = -21.456;      

    const int N = 11;
    double B_mT[N]     = {5.1, 9.4, 15.9, 32.5, 54.1, 82.2, 107.1, 130.3, 156.7, 166.1, 189.2};
    double V_out_mV[N] = {-0.1, 1.5, 2.7, 6.4, 12.1, 18.5, 24.5, 30.7, 36.2, 39.1, 44.7};

    const double sigma_B    = 0.1; 
    const double sigma_Vout = 0.1; 

    double V_H_uV[N];
    double B_err[N];
    double V_H_err[N];

    for (int i = 0; i < N; i++) {
        
        V_H_uV[i]  = ((V_out_mV[i] * 1000.0) / G) - V_offset_uV;
        B_err[i]   = sigma_B;
        V_H_err[i] = (sigma_Vout * 1000.0) / G;
    }

    TGraphErrors *gr = new TGraphErrors(N, B_mT, V_H_uV, B_err, V_H_err);
    gr->SetTitle("Hall Voltage vs. Magnetic Field (I = 14.73 mA); Magnetic Field #tilde{B} (mT); Hall Voltage V_{H} (#muV)");
    gr->SetMarkerStyle(2);
    gr->SetMarkerSize(1.1);
    gr->SetMarkerColor(kBlue + 2);
    gr->Draw("AP");

    TF1 *linFit = new TF1("linFit", "[0] + [1]*x", 0.0, 195.0);
    linFit->SetParameters(12.0, 1.82);
    linFit->SetParNames("p0 (#muV)", "m2 (#muV/mT)");
    linFit->SetLineColor(kRed);
    linFit->SetLineWidth(3);
    gr->Fit(linFit, "R");

    c1->Update();
    c1->SaveAs("part2_hall_field_scan.pdf");

    
    double m2_uV_mT  = linFit->GetParameter(1);
    double m2_err_uV = linFit->GetParError(1);

    double m2_SI     = m2_uV_mT * 1e-3; 
    double m2_err_SI = m2_err_uV * 1e-3;

    double alpha     = m2_SI / I_A; 
    double alpha_err = alpha * std::sqrt(std::pow(m2_err_SI / m2_SI, 2) + std::pow(I_err_A / I_A, 2));

    double R_H     = alpha * t_m; 
    double R_H_err = alpha_err * t_m;

    double rho     = 1.0 / R_H;
    double rho_err = rho * (R_H_err / R_H);

    double n_cm3     = (rho / e_charge) * 1e-6; 
    double n_cm3_err = (rho_err / e_charge) * 1e-6;

    double C_mT     = (-beta_SI / alpha) * 1000.0; 
    double C_mT_err = std::abs(C_mT) * std::sqrt(std::pow(beta_err_SI / beta_SI, 2) + std::pow(alpha_err / alpha, 2));

    std::cout << "\n================ PART 2 FIT RESULTS ================" << std::endl;
    std::cout << "p0 (Intercept)         : " << linFit->GetParameter(0) << " +/- " << linFit->GetParError(0) << " uV" << std::endl;
    std::cout << "m2 (Slope)             : " << m2_uV_mT << " +/- " << m2_err_uV << " uV/mT" << std::endl;
    std::cout << "Chi2 / ndf             : " << linFit->GetChisquare() << " / " << linFit->GetNDF() << std::endl;
    std::cout << "alpha                  : (" << alpha << " +/- " << alpha_err << ") Ohm/T" << std::endl;
    std::cout << "Hall Coeff R_H         : (" << R_H << " +/- " << R_H_err << ") m^3/C" << std::endl;
    std::cout << "Charge Density rho     : (" << rho << " +/- " << rho_err << ") C/m^3" << std::endl;
    std::cout << "Carrier Conc. n        : (" << n_cm3 / 1e20 << " +/- " << n_cm3_err / 1e20 << ") x 10^20 cm^-3" << std::endl;
    std::cout << "Effective Offset C     : (" << C_mT << " +/- " << C_mT_err << ") mT" << std::endl;
    std::cout << "====================================================\n" << std::endl;
}