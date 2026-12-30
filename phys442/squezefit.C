{
  
    double x[12]  = {2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4};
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

    TCanvas *c1 = new TCanvas("c1", "Lambda vs Squeeze", 800, 600);
    c1->SetGrid();

    TGraphErrors *gr = new TGraphErrors(12, x, y, ex, ey);
    gr->SetTitle("Decay Constant (\\lambda) vs Number of Squeezes; Number of Squeezes; Decay Constant \\lambda (s^{-1})");
    gr->SetMarkerStyle(21);
    gr->SetMarkerColor(kBlue);
    gr->SetMarkerSize(1.2);
    gr->SetLineColor(kBlue);
    gr->SetLineWidth(2);

    gr->GetXaxis()->SetLimits(1.5, 4.5);
    gr->GetYaxis()->SetRangeUser(0.007, 0.016);
    
    gr->Draw("AP");

    TF1 *fitFunc = new TF1("fitFunc", "pol1", 1.5, 4.5);
    fitFunc->SetLineColor(kRed);
    fitFunc->SetLineStyle(2);
    gr->Fit(fitFunc);
    
    gStyle->SetOptFit(1111);
}
