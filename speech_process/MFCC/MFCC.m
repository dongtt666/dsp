% MFCC 

A=load('MFCCcoef.txt');
% subplot(2,1,1)
% plot(A);title('MFCC');
% ylabel('幅值');
% title('一维数组及其幅值的关系')
% [h,w]=size(A);
% C=size(A);
% subplot(2,1,2)
% plot([1,w],C);
% xlabel('维数');
% ylabel('幅值');
% title('维数于幅值的关系')
% figure(2);
%B=reshape(A,13,length(A)/13);  % 一维转2维数组----13维系数
imagesc(A');
%axis xy;
colorbar;

figure;
B=load('speech.txt');
C=reshape(B,length(B)/13,13);  % 一维转2维数组----13维系数
imagesc(C);
colorbar;
