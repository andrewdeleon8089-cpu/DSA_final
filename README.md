Inventory Management System

A console application built with C++ for tracking and managing business inventory using structured data management and recursive computation.

Features

Product Management — Add new products with a unique product ID, name, price, quantity, unit of measurement, and customizable minimum stock level

Stock Updates — Add or remove stock from existing products with an optional reason, and automatic validation to prevent removal beyond available quantity

Inventory Display — View all products in a formatted table showing quantity, unit, price, and total value per product with low stock flagging

Low Stock Monitoring — Automatically warns after every stock removal if a product falls below its minimum level, and displays a full low stock report on demand with CRITICAL or LOW status labels

Report Generation — Produces a complete inventory summary showing total products, total units, total inventory value, low stock count, out of stock count, total transactions, and a breakdown of products needing attention

Transaction History — Maintains a complete sequential log of all stock movements including timestamp, product ID, action type, quantity, and reason, with optional filtering by product ID

Recursive Value Computation — Calculates total inventory value using a recursive function that traverses all products one by one until every item has been accounted for

Data Structures — Built on a map<string, Product> for fast product lookup, a vector<Transaction> for sequential transaction logging, and struct for organized product and transaction data representation
