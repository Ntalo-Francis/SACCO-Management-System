-- Fixed version of saccodb
CREATE DATABASE IF NOT EXISTS `saccodb` 
  DEFAULT CHARACTER SET utf8mb4 
  COLLATE utf8mb4_general_ci;
USE `saccodb`;

SET NAMES utf8mb4;
SET time_zone = '+00:00';
SET foreign_key_checks = 0;

-- Drop all tables to recreate cleanly
DROP TABLE IF EXISTS `loanrepayment`;
DROP TABLE IF EXISTS `loan`;
DROP TABLE IF EXISTS `savings`;
DROP TABLE IF EXISTS `account`;
DROP TABLE IF EXISTS `member`;

-- Table: member
CREATE TABLE `member` (
  `memberId` VARCHAR(10) NOT NULL,
  `firstName` VARCHAR(15) NOT NULL,
  `lastName` VARCHAR(15) NOT NULL,
  `gender` CHAR(1) DEFAULT NULL,
  `Contact` VARCHAR(10) DEFAULT NULL,
  `address` VARCHAR(20) DEFAULT NULL,
  `dateJoined` DATE DEFAULT CURRENT_DATE,
  PRIMARY KEY (`memberId`),
  UNIQUE KEY `Contact` (`Contact`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

INSERT INTO `member` VALUES 
('MM002','Agash','Alison','M','0772991938','Katabi','2025-10-30'),
('MM001','Ntalo','Francis','M','0772991937','Luweero','2025-11-09');

-- Table: account
CREATE TABLE `account` (
  `AccountID` INT NOT NULL AUTO_INCREMENT,
  `MemberID` VARCHAR(10) NOT NULL,
  `AccountNumber` VARCHAR(20) NOT NULL,
  `OpenDate` DATE DEFAULT CURRENT_DATE,
  `Balance` DECIMAL(10,2) DEFAULT 0.00,
  PRIMARY KEY (`AccountID`),
  UNIQUE KEY `AccountNumber` (`AccountNumber`),
  KEY `MemberID` (`MemberID`),
  CONSTRAINT `account_ibfk_1` FOREIGN KEY (`MemberID`) REFERENCES `member` (`memberId`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

INSERT INTO `account` VALUES 
(4,'MM002','ACN0005135X','2025-10-30',43000.00),
(6,'MM001','ACN0003841X','2025-11-09',45000.00);

-- Table: loan
CREATE TABLE `loan` (
  `loanId` INT NOT NULL AUTO_INCREMENT,
  `memberId` VARCHAR(10) NOT NULL,
  `loanAmount` DECIMAL(10,2) NOT NULL,
  `interestRate` DECIMAL(5,2) DEFAULT 10.00,
  `loanDate` DATE DEFAULT CURRENT_DATE,
  `dueDate` DATE DEFAULT NULL,
  PRIMARY KEY (`loanId`),
  KEY `loan_ibfk_1` (`memberId`),
  CONSTRAINT `loan_ibfk_1` FOREIGN KEY (`memberId`) REFERENCES `member` (`memberId`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

INSERT INTO `loan` VALUES 
(2,'MM002',60000.00,2.00,'2025-10-30','2025-11-27');

-- Table: loanrepayment
CREATE TABLE `loanrepayment` (
  `repaymentId` INT NOT NULL AUTO_INCREMENT,
  `loanId` INT NOT NULL,
  `amountPaid` DECIMAL(10,2) NOT NULL,
  `paymentDate` DATE DEFAULT CURRENT_DATE,
  `balanceRemaining` DECIMAL(10,2) DEFAULT NULL,
  PRIMARY KEY (`repaymentId`),
  KEY `loanrepayment_ibfk_1` (`loanId`),
  CONSTRAINT `loanrepayment_ibfk_1` FOREIGN KEY (`loanId`) REFERENCES `loan` (`loanId`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

INSERT INTO `loanrepayment` VALUES 
(2,2,60000.00,'2025-10-30',0.00);

-- Table: savings
CREATE TABLE `savings` (
  `savingsId` INT NOT NULL AUTO_INCREMENT,
  `memberId` VARCHAR(10) NOT NULL,
  `amount` DECIMAL(10,2) NOT NULL,
  `transactionType` ENUM('Deposit','Withdraw') NOT NULL,
  `transactionDate` DATE DEFAULT CURRENT_DATE,
  PRIMARY KEY (`savingsId`),
  KEY `memberId` (`memberId`),
  CONSTRAINT `savings_ibfk_1` FOREIGN KEY (`memberId`) REFERENCES `member` (`memberId`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

INSERT INTO `savings` VALUES 
(1,'MM002',20000.00,'Deposit','2025-10-30');

SET foreign_key_checks = 1;
