{
 gStyle->SetOptFit(1111);
   TCanvas *c1 = new TCanvas("c1", "Canvas", 1400, 900);
   c1->SetGrid();


   TGraphErrors *mygraph = new TGraphErrors("renkdata.txt");
   mygraph->SetTitle("Frequency - Energy Graph");

   mygraph->Draw("A*");
   mygraph->Print();
   
   mygraph->GetXaxis()->SetTitle("Frequency (x 10^{14}Hz)");
   mygraph->GetYaxis()->SetTitle("Stopping Energy (eV)");


   mygraph->GetXaxis()->SetLimits(4,8);
   mygraph->SetMinimum(0.2);
   mygraph->SetMaximum(0.8);


   TF1 *renkfit = new TF1("renkfit", "pol1", 4, 8);
   
   renkfit->SetParameters(-1.5, 4.14); 
   renkfit->SetLineColor(kRed);
   renkfit->SetLineWidth(4);
   
   mygraph->Fit(renkfit, "R");

   c1->Update();
}
