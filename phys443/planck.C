{
    gStyle->SetOptFit(1111);
    TCanvas *c1 = new TCanvas("c1", "Planck Scaled Fit", 1000, 700);
    c1->SetGrid();

    const int N = 6;
  
    double f_sc[N]     = {3.67691, 4.47899, 5.30498, 5.97584, 6.83851, 7.63350};
    double f_err_sc[N] = {0.78881, 0.99222, 1.44765, 1.57625, 1.90403, 2.09584};


    double E_sc[N]     = {2.40327, 2.88392, 3.36457, 3.84522, 4.32588, 4.80653};
    double E_err_sc[N] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0};

    TGraphErrors *gr = new TGraphErrors(N, f_sc, E_sc, f_err_sc, E_err_sc);
    gr->SetTitle("Duane-Hunt Law;Maximum Frequency f_{max} (10^{18} Hz);Kinetic Energy E (10^{-15} J)");
    gr->SetMarkerStyle(21);
    gr->SetMarkerSize(1.1);
    gr->SetMarkerColor(kBlue+2);
    gr->Draw("AP");

    TF1 *fitFunc = new TF1("fitFunc", "[0] + [1]*x", 3.0, 8.5);
    fitFunc->SetParameters(0.15, 0.61);
    fitFunc->SetParNames("E_0 (10^{-15} J)", "h (10^{-33} J s)");
    fitFunc->SetLineColor(kRed);
    fitFunc->SetLineWidth(3);

    gr->Fit(fitFunc, "R");

    double h_val = fitFunc->GetParameter(1) * 1e-33; 
    double h_err = fitFunc->GetParError(1) * 1e-33;
    double h_lit = 6.62607015e-34;
    double rel_err = std::abs(h_val - h_lit) / h_lit * 100.0;

    std::cout << "\n================= SCALED PLANCK RESULTS =================" << std::endl;
    std::cout << "Planck h           : (" << h_val << " +/- " << h_err << ") J s" << std::endl;
    std::cout << "Relative Error (%) : %" << rel_err << std::endl;
    std::cout << "Chi2 / ndf         : " << fitFunc->GetChisquare() / fitFunc->GetNDF() << std::endl;
    std::cout << "=========================================================\n" << std::endl;
}