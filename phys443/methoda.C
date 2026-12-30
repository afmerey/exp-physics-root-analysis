{
    gStyle->SetOptFit(1111);
    gStyle->SetOptStat(1110);
    TCanvas *c2 = new TCanvas("c2", "Method A Final Weighted Histogram", 900, 700);
    c2->SetGrid();

    
    const int N = 10;
    double E_exp[N]     = {18.4776, 18.3661, 18.3897, 18.2580, 18.3728, 18.3599, 18.3250, 18.4203, 18.2932, 18.4058};
    double E_exp_err[N] = {0.0073, 0.0071, 0.0074, 0.0074, 0.0079, 0.0052, 0.0081, 0.0053, 0.0080, 0.0062};


    TH1D *hMethodA = new TH1D("hMethodA", "Weighted Histogram of Excitation Energies;#Delta E (eV);Weighted Counts", 14, 18.20, 18.55);
    hMethodA->Sumw2();

    for (int i = 0; i < N; i++) {
        double weight = 1.0 / (E_exp_err[i] * E_exp_err[i]);
        hMethodA->Fill(E_exp[i], weight);
    }

    hMethodA->SetFillColor(kAzure + 7);
    hMethodA->SetLineColor(kBlue + 2);
    hMethodA->SetLineWidth(2);
    hMethodA->Draw("HIST");

    
    TF1 *finalGauss = new TF1("finalGauss", "gaus", 18.22, 18.52);
    finalGauss->SetParameters(hMethodA->GetMaximum(), 18.37, 0.06);
    finalGauss->SetLineColor(kRed);
    finalGauss->SetLineWidth(3);
    finalGauss->SetParNames("Constant", "E (Mean)", "#sigma");

    hMethodA->Fit(finalGauss, "R");

    c2->Update();

    double finalE = finalGauss->GetParameter(1);
    double finalErr = finalGauss->GetParError(1);
    double litE = 18.70; 
    double relError = std::abs(finalE - litE) / litE * 100.0;


}