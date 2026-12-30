{
    gStyle->SetOptFit(1111);
    TCanvas *c2 = new TCanvas("c2", "Calibration Line", 900, 700);
    c2->SetGrid();

 
    const int N = 5;
    double th_theor[N] = {7.222, 12.951, 14.561, 19.644, 22.156};
    double th_theor_err[N] = {0.0, 0.0, 0.0, 0.0, 0.0}; // Teorik açı hatasız kabul edilir

  
    double th_exp[N] = {7.5640, 13.3962, 15.0712, 20.0843, 22.6648}; 

    double th_exp_err[N] = {0.0118, 0.0203, 0.0210, 0.0213, 0.0212}; 

    TGraphErrors *calGraph = new TGraphErrors(N, th_exp, th_theor, th_exp_err, th_theor_err);
    calGraph->SetTitle("Calibration of Angles;Experimental #theta_{exp} (#circ);Nominal #theta_{theor} (#circ)");
    calGraph->SetMarkerStyle(21);
    calGraph->SetMarkerColor(kBlue);
    calGraph->SetMarkerSize(1.2);
    calGraph->Draw("AP");

    // Lineer Fit: y = p0 + p1*x
    TF1 *calFit = new TF1("calFit", "[0] + [1]*x", 5.0, 25.0);
    calFit->SetParameters(-0.3, 0.99);
    calFit->SetLineColor(kRed);
    calFit->SetLineWidth(3);
    calFit->SetParNames("p0 (Offset)", "p1 (Slope)");

    calGraph->Fit(calFit, "R");

    c2->Update();
    c2->SaveAs("calibration_linear_fit.pdf");
}                                         