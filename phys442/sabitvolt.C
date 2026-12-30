{
   gStyle->SetOptFit(1111);
   TCanvas *c1 = new TCanvas("c1", "Canvas", 1400, 900);
   c1->SetGrid();

  
   TGraphErrors *mygraph = new TGraphErrors("sabitvolt2.txt", "%lg %lg %lg %lg");
   mygraph->SetTitle("2V/r^{2} vs B^{2} Graph for Constant V = 144.3 V");

   mygraph->Draw("A*");
   mygraph->Print();
   
   mygraph->GetXaxis()->SetTitle("B^{2} (T^{2})");
   mygraph->GetYaxis()->SetTitle("2V/r^{2} (V/m^{2})");

   
   mygraph->GetXaxis()->SetLimits(0, 5.5e-6);
   
  
   mygraph->SetMinimum(0);
   mygraph->SetMaximum(900000);

   
   TF1 *fitT = new TF1("fitT", "pol1", 0, 5.5e-6); 
   
   fitT->SetParameters(0, 1.7e11); 
   fitT->SetLineColor(kRed); 
   fitT->SetLineWidth(4);
   
   mygraph->Fit(fitT, "R");
}
