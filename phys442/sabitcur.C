{
   gStyle->SetOptFit(1111);
   TCanvas *c1 = new TCanvas("c1", "Canvas", 1400, 900);
   c1->SetGrid();

  
   TGraphErrors *mygraph = new TGraphErrors("sabitcur2.txt", "%lg %lg %lg %lg");
   mygraph->SetTitle("B^{2}r^{2} vs 2V Graph for Constant I = 1.47 A");

   mygraph->Draw("A*");
   mygraph->Print();
   
   mygraph->GetXaxis()->SetTitle("B^{2}r^{2} (T^{2}m^{2})");
   mygraph->GetYaxis()->SetTitle("2V (V)");

   
   mygraph->GetXaxis()->SetLimits(0, 3.5e-9);
   
  
   mygraph->SetMinimum(0);
   mygraph->SetMaximum(600);


   TF1 *fitT = new TF1("fitT", "pol1", 0, 3.5e-9); 
   

   fitT->SetParameters(0, 1.7e11); 
   fitT->SetLineColor(kBlue);
   fitT->SetLineWidth(4);
   
   mygraph->Fit(fitT, "R");
}
