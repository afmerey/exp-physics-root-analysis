{
    gStyle->SetOptFit(1111);
    TCanvas *c1 = new TCanvas("c1", "n=0 Durumu", 800, 600);
    
  
    TH1F *h0 = new TH1F("h0", "Histogram plot for n=0; Time differences between succesive pulses (s); Frequency of time differences", 25, 0, 50);
    

    std::ifstream file0("data_n0.txt");
    double val0;
    while (file0 >> val0) h0->Fill(val0);
    file0.close();


    TF1 *fit0 = new TF1("fit0", "[0] * [1] * exp(-[1] * x)", 0, 50);
    

    fit0->SetParameters(h0->GetMaximum() / 0.1, 0.10);
    fit0->SetLineColor(kBlue);
    fit0->SetLineWidth(3);
    
    h0->SetFillColor(kGreen+1);
    h0->Draw("HIST");
    fit0->Draw("SAME");
    h0->Fit(fit0, "R");


    
}                                                                                                                                                                
