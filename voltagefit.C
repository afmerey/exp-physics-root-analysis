{
    
    double x[12]  = {3.0, 3.0, 3.0, 3.5, 3.5, 3.5, 4.0, 4.0, 4.0, 4.5, 4.5, 4.5};
    double ex[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    
    
    double y[12]  = {
        0.0119994, 0.0114995, 0.0087111,
        0.0112496, 0.0132508, 0.0138070,
        0.0124370, 0.0140408, 0.0111839,
        0.0122256, 0.0117767, 0.0126781
    };
    
    double ey[12] = {
        0.000175681, 0.000151536, 0.000176249,
        0.000187917, 0.000122074, 0.000138151,
        0.000097843, 0.000186495, 0.000132923,
        0.000092147, 0.000170430, 0.000086239
    };

    
    TCanvas *c2 = new TCanvas("c2", "Lambda vs Voltage", 800, 600);
    c2->SetGrid(); 
    
    TGraphErrors *gr2 = new TGraphErrors(12, x, y, ex, ey);
    gr2->SetTitle("Decay Constant (\\lambda) vs High Voltage; High Voltage (kV); Decay Constant \\lambda (s^{-1})");
    
    
    gr2->SetMarkerStyle(21); 
    gr2->SetMarkerColor(kGreen+2); 
    gr2->SetMarkerSize(1.2);
    gr2->SetLineColor(kGreen+2);
    gr2->SetLineWidth(2);

    
    gr2->GetXaxis()->SetLimits(2.5, 5.0);
    gr2->GetYaxis()->SetRangeUser(0.007, 0.016);
    
    
    gr2->Draw("AP");


    TF1 *fitFunc2 = new TF1("fitFunc2", "pol1", 2.5, 5.0);
    fitFunc2->SetLineColor(kRed);
    fitFunc2->SetLineStyle(2); 
    gr2->Fit(fitFunc2); 
    
  
    gStyle->SetOptFit(1111);

}
