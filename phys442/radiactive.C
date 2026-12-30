{
    gStyle->SetOptFit(1111);
    TCanvas *c1 = new TCanvas();
    c1->SetWindowSize(1400, 900);
    c1->SetGrid();

    
    TGraphErrors *mygraph = new TGraphErrors("data_4500V_4sq.txt");
    
    mygraph->SetTitle("Radon-220 Decay (4500V 4sq); Time T (s); 1/s (s^{-1})");
    mygraph->SetMarkerStyle(21);
    mygraph->SetMarkerColor(kBlue);

    mygraph->Draw("A*"); 

    
    double x_min = mygraph->GetXaxis()->GetXmin();
    double x_max = mygraph->GetXaxis()->GetXmax();
    
    TF1 *expo_fit = new TF1("expo_fit", "[0]*exp([1]*x)", x_min, x_max);
    
    expo_fit->SetParameters(0.4, -0.012); 
    
    expo_fit->SetLineColor(kRed);
    expo_fit->SetLineWidth(3); 
    
    mygraph->Fit(expo_fit, "R+");

    double lambda = -expo_fit->GetParameter(1);
    cout << "\n========================================" << endl;
    cout << "Lambda      = " << lambda << " +- " << expo_fit->GetParError(1) << " s^-1" << endl;
    cout << "half-life   = " << log(2.0)/lambda << " s" << endl;
    cout << "========================================\n" << endl;
}
