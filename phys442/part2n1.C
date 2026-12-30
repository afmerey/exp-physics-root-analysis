{
    gStyle->SetOptFit(1111);
    TCanvas *c2 = new TCanvas("c2", "n=1 Durumu", 800, 600);
    
    TH1F *h1 = new TH1F("h1", "Histogram plot for n=1; Time differences between succesive pulses (s); Frequency of time differences", 15, 0, 60);
    
    std::ifstream file1("data_n1.txt");
    double val1;
    while (file1 >> val1) h1->Fill(val1);
    file1.close();


    TF1 *fit1 = new TF1("fit1", "[0] * pow([1], 2) * x * exp(-[1] * x)", 0, 60);
    

    fit1->SetParameters(h1->GetMaximum() / 0.0671, 0.06);
    fit1->SetLineColor(kRed);
    fit1->SetLineWidth(3);
    
    h1->SetFillColor(kCyan-3);
    h1->Draw("HIST");
    fit1->Draw("SAME");
    h1->Fit(fit1, "R");
}                                                                                                
